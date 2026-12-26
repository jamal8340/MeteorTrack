#include "meteortrack/VideoExporter.hpp"
#include "meteortrack/VideoReader.hpp"

#include <opencv2/videoio.hpp>
#include <opencv2/imgproc.hpp>
#include <cmath>

std::expected<void, std::string>
VideoExporter::exportClip(
    const std::string& inputPath,
    const std::string& outputPath,
    const MeteorTrack& track,
    const ExportOptions& options
) const
{
    if (track.samples.empty()){
        return std::unexpected("Empty track");
    }

    VideoReader reader;

    auto result = reader.open(inputPath);

    if (!result){
        return std::unexpected(result.error());
    }

    double fps = reader.getFPS();

    if (!std::isfinite(fps) || fps <= 0.0){
        return std::unexpected("Invalid FPS");
    }

    auto firstFrame = track.samples.front().frameIndex;
    auto lastFrame = track.samples.back().frameIndex;

    if (firstFrame == 0 || lastFrame < firstFrame){
        return std::unexpected("Invalid frame range");
    }

    if (!std::isfinite(options.secondsBefore) ||
        !std::isfinite(options.secondsAfter) ||
        options.secondsBefore < 0.0 ||
        options.secondsAfter < 0.0){
        return std::unexpected("Invalid clip padding");
    }

    auto framesBefore = static_cast<std::size_t>(
        std::round(options.secondsBefore * fps)
    );

    auto framesAfter = static_cast<std::size_t>(
        std::round(options.secondsAfter * fps)
    );

    auto clipStart = firstFrame > framesBefore
        ? firstFrame - framesBefore
        : 1;

    auto clipEnd = lastFrame + framesAfter;

    cv::Size frameSize(reader.getWidth(), reader.getHeight());

    cv::VideoWriter writer;

    int codec = cv::VideoWriter::fourcc('m', 'p', '4', 'v');

    if (!writer.open(outputPath, codec, fps, frameSize, true)){
        return std::unexpected("Cannot open video writer");
    }

    cv::Mat frame;
    std::size_t writtenFrames = 0;

    while (reader.read(frame)){
        auto frameIndex = reader.getFrameIndex();

        if (frameIndex < clipStart ){
            continue;
        }

        if (frameIndex > clipEnd ){
            break;
        }

        if (options.showTrajectory){
            for (std::size_t i = 1; i < track.samples.size(); i++){
                const auto& previous = track.samples[i-1];
                const auto& current = track.samples[i];

                if (current.frameIndex > frameIndex){
                    break;
                }

                auto centroidPrev = previous.candidate.centroid;
                auto centroidCurr = current.candidate.centroid;

                cv::line(frame, cv::Point(centroidPrev),
                        cv::Point(centroidCurr),
                        cv::Scalar(255,255,0), 2, cv::LINE_AA);
            }
        }

        for (const auto& sample : track.samples){
            if (sample.frameIndex == frameIndex){

                if (options.showBoundingBox){
                    cv::Point2f vertices[4];
                    sample.candidate.rotatedBox.points(vertices);

                    for (int i = 0; i < 4; i++){
                        cv::Point start = vertices[i];
                        cv::Point end = vertices[(i+1) % 4];

                        cv::line(frame, start, end,
                                cv::Scalar(0,255,0), 2, cv::LINE_AA);
                    }
                }

                if (options.showCentroid){
                    cv::circle(frame,
                            cv::Point(sample.candidate.centroid),
                            3, cv::Scalar(0,0,255), -1);
                }

                break;
            }
        }

        if (!writer.write(frame)){
            return std::unexpected("Cannot write frame");
        }
        writtenFrames++;
        
    }

    writer.release();

    if (writtenFrames < lastFrame - clipStart + 1){
        return std::unexpected("Incomplete video export");
    }
    return {};
}