#include "meteortrack/CsvExporter.hpp"
#include <fstream>
#include <cmath>
#include <iomanip>
#include <locale>

std::expected<void, std::string>
CsvExporter::exportSummary(
    const std::string& path,
    const std::vector<MeteorMetrics>& metrics
) const
{
    std::ofstream file(path);

    if (!file.is_open()){
        return std::unexpected("Cannot open file: " + path);
    }

    file.imbue(std::locale::classic());
    file << std::setprecision(10);

    file << "id,firstFrame,lastFrame,sampleCount,"
         << "duration,pathLength,displacement,"
         << "averageSpeed,maxSpeed,direction,"
         << "averageBrightness,minBrightness,peakBrightness,"
         << "brightnessStdDev,peakTotalBrightness\n";
    
    for (const auto& metric : metrics){
        file << metric.id << ','
            << metric.firstFrame << ','
            << metric.lastFrame << ','
            << metric.sampleCount << ','
            << metric.duration << ','
            << metric.pathLength << ','
            << metric.displacement << ','
            << metric.averageSpeed << ','
            << metric.maxSpeed << ',';
            if (metric.direction.has_value()){
                file << metric.direction.value();
            }
            file << ','
            << metric.averageBrightness << ','
            << metric.minBrightness << ','
            << metric.peakBrightness << ','
            << metric.brightnessStdDev << ','
            << metric.peakTotalBrightness <<'\n';
    }

    file.close();

    if (!file){
        return std::unexpected("Cannot write file: " + path);
    }

    return {};
}

std::expected<void, std::string>
CsvExporter::exportSamples(
    const std::string& path,
    const MeteorTrack& track,
    double fps
) const
{
    if (track.samples.empty()){
        return std::unexpected("Empty track");
    }

    if (!std::isfinite(fps) || fps <= 0.0){
        return std::unexpected("Invalid FPS");
    }

    std::ofstream file(path);

    if (!file.is_open()){
        return std::unexpected("Cannot open file: " + path);
    }

    file.imbue(std::locale::classic());
    file << std::setprecision(10);

    file << "frame,time,x,y,area,majorAxis,minorAxis,"
         << "elongation,angle,meanBrightness,"
         << "maxBrightness,totalBrightness\n";

    auto firstFrame = track.samples.front().frameIndex;

    for (const auto& sample : track.samples){
        double time = (sample.frameIndex - firstFrame) / fps;

        const auto& candidate = sample.candidate;

        file << sample.frameIndex << ','
            << time << ','
            << candidate.centroid.x << ','
            << candidate.centroid.y << ','
            << candidate.area << ','
            << candidate.majorAxis << ','
            << candidate.minorAxis << ','
            << candidate.elongation << ','
            << candidate.angle << ','
            << candidate.meanBrightness << ','
            << candidate.maxBrightness << ','
            << candidate.totalBrightness << '\n';
    }

    file.close();

    if (!file){
        return std::unexpected("Cannot write file: " + path);
    }

    return {};
}