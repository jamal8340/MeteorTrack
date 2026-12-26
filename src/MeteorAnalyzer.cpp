#include "meteortrack/MeteorAnalyzer.hpp"
#include <cmath>
#include <algorithm>
#include <numbers>
#include <boost/accumulators/accumulators.hpp>
#include <boost/accumulators/statistics.hpp>

std::expected<MeteorMetrics, std::string>
MeteorAnalyzer::analyze(
    const MeteorTrack& track,
    double fps
) const
{
    if (!std::isfinite(fps) || fps <= 0.0){
        return std::unexpected("Invalid FPS");
    }

    if (track.samples.size() < 2){
        return std::unexpected("Not enough samples");
    }

    MeteorMetrics metrics{};

    const auto& first = track.samples.front();
    const auto& last = track.samples.back();

    metrics.id = track.id;
    metrics.firstFrame = first.frameIndex;
    metrics.lastFrame = last.frameIndex;
    metrics.sampleCount = track.samples.size();

    if (metrics.lastFrame <= metrics.firstFrame){
        return std::unexpected("Invalid frame order");
    }

    metrics.duration = (metrics.lastFrame - metrics.firstFrame) / fps;
    cv::Point2d displacement =
    last.candidate.centroid - first.candidate.centroid;

    metrics.displacement = std::hypot(displacement.x, displacement.y);

    for (std::size_t i = 1; i<track.samples.size(); i++){
        const auto& previous =track.samples[i-1];
        const auto& current = track.samples[i];
        if (current.frameIndex <= previous.frameIndex){
            return std::unexpected("Invalid frame order");
        }

        cv::Point2d diff = current.candidate.centroid - previous.candidate.centroid;
        double dist = std::hypot (diff.x, diff.y);

        metrics.pathLength = dist + metrics.pathLength;

        double time = (current.frameIndex - previous.frameIndex) / fps;

        double v = dist / time;
        if (v > metrics.maxSpeed){
            metrics.maxSpeed = v;
        }


    }

    metrics.averageSpeed = metrics.pathLength / metrics.duration;


    if (metrics.displacement > 0.0){
        double angle = std::atan2(displacement.y, displacement.x)
                    * 180.0 / std::numbers::pi;

        if (angle < 0.0){
            angle += 360.0;
        }

        metrics.direction = angle;
    }
    using namespace boost::accumulators;

    accumulator_set<double, stats<tag::mean, tag::min, tag::variance>> brightnessAcc;

    accumulator_set<double, stats<tag::max>> peakAcc;

    accumulator_set<double, stats<tag::max>> totalAcc;

    for (const auto& sample : track.samples){
    brightnessAcc(sample.candidate.meanBrightness);
    peakAcc(sample.candidate.maxBrightness);
    totalAcc(sample.candidate.totalBrightness);
    }

    metrics.averageBrightness = mean(brightnessAcc);
    metrics.minBrightness = (min)(brightnessAcc);
    metrics.peakBrightness = (max)(peakAcc);
    metrics.peakTotalBrightness = (max)(totalAcc);
    metrics.brightnessStdDev = std::sqrt(std::max(0.0, variance(brightnessAcc)));

    return metrics;
}