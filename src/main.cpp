
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <boost/version.hpp>
#include <string>
#include <expected>
#include "meteortrack/VideoReader.hpp"
#include <chrono>
#include "meteortrack/MotionDetector.hpp"
#include "meteortrack/CandidateDetector.hpp"
#include <ranges>
#include "meteortrack/MeteorTracker.hpp"
#include "meteortrack/MeteorAnalyzer.hpp"
#include "meteortrack/VideoExporter.hpp"
#include "meteortrack/CsvExporter.hpp"
#include <algorithm>
#include <vector>

const cv::Scalar colorBlack(0,0,0);
const cv::Scalar colorWhite(255,255,255);
const cv::Scalar colorBlue(255,0,0);
const cv::Scalar colorGreen(0,255,0);
const cv::Scalar colorRed(0,0,255);
void drawLine(
    cv::Mat& image,
    const cv::Point& pointStart,
    const cv::Point& pointEnd,
    cv::Scalar color = colorWhite,
    int linewidth = 3
){
    cv::line(image, pointStart, pointEnd, color , linewidth);
}


int saveImage(const cv::Mat& image,const std::string& name){
    const std::string filename = name + ".png";
    if (! cv::imwrite(filename, image)){
        std::cerr << "Error occured during saving image to png file!";
        return 1;
    }
    
    return 0;
}

std::expected<cv::Mat, std::string> loadImage(const std::string& path, const int flag = cv::IMREAD_GRAYSCALE){
    auto image = cv::imread(path,flag);
    if (!image.empty()){
        return image;
    }else {
        return std::unexpected ("Cannot open file! " + path);
    }

}

void showImageInfo(cv::Mat& image){
    std::cout << "size: " << image.cols << "x" << image.rows <<'\n';
    std::cout << "channels: " << image.channels() << '\n';
}

void showBrightnessInfo(const cv::Mat& image){
     double minVal;
     double maxVal;
     cv::Point minLocation;
     cv::Point maxLocation;
     cv::minMaxLoc(image, &minVal, &maxVal, &minLocation,&maxLocation);

     std::cout << "Minimum brightness: " << minVal << '\n';
     std::cout << "Maximum brightness: " << maxVal << '\n';
     std::cout << "Position of min brightness: " << minLocation.x << " " << minLocation.y << '\n';
     std::cout << "Position of max brightness: " << maxLocation.x << " " << maxLocation.y << '\n';
     
}

cv::Mat createBrightnessMask(
    const cv::Mat& image,
    double threshold = 150.0
){
    cv::Mat mask;
    cv::threshold(image, mask, threshold,255,cv::THRESH_BINARY);
    return mask;
}


void drawRotatedRectangle(
    cv::Mat& image,
    const cv::RotatedRect& rect,
    cv::Scalar color = colorGreen,
    int thickness = 2
){
    cv::Point2f vertices[4];
    rect.points(vertices);
    for (int i = 0; i < 4; ++i)
        {
            cv::Point start = vertices[i];
            cv::Point end = vertices[(i + 1) % 4];

            drawLine(image, start, end, color, thickness);
        }

};

int main()
{
    std::cout << "MeteorTrack v0.1\n";
    std::cout << "Meteor Detection and Analysis System\n";
    std::cout << "OpenCV version: " << CV_VERSION << '\n';
    std::cout << "Boost version: " << BOOST_LIB_VERSION <<'\n';
    

    VideoReader reader;
    auto result = reader.open("data/meteor.mp4");
    if (!result){
        std::cerr << (result.error());
        return 1;
       }

    std::cout << "FPS: "<< reader.getFPS() << '\n';
    std::cout << "size in px: "<< reader.getWidth() <<"x"<< reader.getHeight() << '\n';
    
    cv::Mat frame;
    MotionDetector detector(25.0);
    CandidateDetector candidateDetector(20);
    MeteorTracker tracker(60.0, 4);

    auto start = std::chrono::steady_clock::now();
    int savedFrames = 0;

    constexpr std::size_t maxCandidatesPerFrame = 10;
    std::size_t rejectedFrames = 0;

    while (reader.read(frame)){
        
        cv::Mat mask = detector.process(frame);
        auto candidates = candidateDetector.detect(mask, frame);
        if (candidates.size() > maxCandidatesPerFrame){
            std::cout << "Frame " << reader.getFrameIndex()
          << " skipped: too many candidates.\n";
            rejectedFrames++;
            tracker.update({}, reader.getFrameIndex());
            continue;
        }
        auto idx = std::to_string(reader.getFrameIndex());
        
        auto filteredCandidates = candidates | std::views::filter(
            [](const Candidate& candidate){
                return candidate.elongation >= 2.5;
            }
        );
        tracker.update(candidates, reader.getFrameIndex());

        if (!filteredCandidates.empty() && savedFrames<10){
            std::cout << "frame: "<< idx << " candidates: " << std::ranges::distance(filteredCandidates) << '\n';
            cv::Mat frameCopy = frame.clone();
            for(const auto& candidate : filteredCandidates){
                    drawRotatedRectangle(frameCopy, candidate.rotatedBox ,colorGreen, 2);
                    cv::Point C(candidate.centroid);
                    cv::circle(frameCopy, C, 3 ,colorRed, -1);
                    std::cout << "Area of candidate: " << candidate.area << " px^2\n";
                    std::cout << "Minor axix: " << candidate.minorAxis << " px\n";
                    std::cout << "Major axix: " << candidate.majorAxis << " px\n";
                    std::cout << "Elongation: " << candidate.elongation << " \n";
                    std::cout << "Angle: " << candidate.angle << " \n";
                    std::cout << "Mean brightness: " << candidate.meanBrightness << '\n';
                    std::cout << "Max brightness: " << candidate.maxBrightness << '\n';
                    std::cout << "Total brightness: " << candidate.totalBrightness << '\n';
                }

            std::string name;
            
            name = "output/frame_cand_" + idx;
            saveImage(frameCopy,name);
            name = "output/mask_cand_" + idx;
            saveImage(mask,name);

            savedFrames++;

        }
    }


    tracker.finish();
    const auto& tracks = tracker.getFinishedTracks();

    auto end = std::chrono::steady_clock::now();
    double elapsedTime = std::chrono::duration<double>(end - start).count();
    auto frameCount = reader.getFrameCount();
    auto frameIndex = reader.getFrameIndex();
    
    double processingSpeed = 0;
    if (elapsedTime > 0.0){
        processingSpeed = frameIndex / elapsedTime;
    } 

    double rejectedPercentage = 0.0;

    if (frameIndex > 0)
    {
        rejectedPercentage = 100.0 * rejectedFrames / frameIndex;
    }
    std::cout << "Elapsed time: " <<elapsedTime <<"s"<<'\n';
    std::cout << "Frames Declared: " <<frameCount <<'\n';
    std::cout << "Frames processed: " <<frameIndex <<'\n';
    std::cout << "Rejected frames: " << rejectedFrames
            << " (" << rejectedPercentage << "%)\n";
    std::cout << "Processing speed: " <<processingSpeed <<"frames/s" << '\n';
    std::cout << "Total tracks: " << tracks.size() << '\n';

    MeteorAnalyzer analyzer;
    CsvExporter csvExporter;
    std::vector<MeteorMetrics> allMetrics;
    for (const auto& track : tracks){
        auto result = analyzer.analyze(track, reader.getFPS());

        if (!result){
            continue;
        }

        const auto& metrics = result.value();
        
        std::cout << "Track ID: " << metrics.id << '\n';
        std::cout << "Samples: " << metrics.sampleCount << '\n';
        std::cout << "First frame: " << metrics.firstFrame << '\n';
        std::cout << "Last frame: " << metrics.lastFrame << '\n';
        std::cout << "Duration: " << metrics.duration << " s\n";
        std::cout << "Path length: " << metrics.pathLength << " px\n";
        std::cout << "Displacement: " << metrics.displacement << " px\n";
        std::cout << "Average speed: " << metrics.averageSpeed << " px/s\n";
        std::cout << "Max speed: " << metrics.maxSpeed << " px/s\n";
        std::cout << "Average brightness: " << metrics.averageBrightness << '\n';
        std::cout << "Min brightness: " << metrics.minBrightness << '\n';
        std::cout << "Peak brightness: " << metrics.peakBrightness << '\n';
        std::cout << "Peak total brightness: " << metrics.peakTotalBrightness << '\n';
        std::cout << "Brightness std dev: " << metrics.brightnessStdDev << '\n';

        if (metrics.direction.has_value()){
            std::cout << "Direction: " << metrics.direction.value() << " deg\n";
        }
        
        std::cout << '\n';
        allMetrics.push_back(metrics);
        std::string csvPath = "output/meteor_" 
                    + std::to_string(track.id) + ".csv";
        auto csvResult = csvExporter.exportSamples(
            csvPath, track, reader.getFPS()
        );
                if (!csvResult){
            std::cerr << csvResult.error() << '\n';
        }
        else{
            std::cout << "CSV exported: " << csvPath << '\n';
        }
    }
    std::ranges::sort(allMetrics, {}, [](const MeteorMetrics& metric){
        return EventOrder{metric.firstFrame, metric.id};
    });
    auto summaryResult = csvExporter.exportSummary(
    "output/summary.csv", allMetrics
    );

    if (!summaryResult){
        std::cerr << summaryResult.error() << '\n';
    }
    else{
        std::cout << "Summary exported successfully\n";
        std::cout << "Analyzed tracks: " << allMetrics.size() << '\n';
    }
    VideoExporter exporter;

    ExportOptions options;
    options.secondsBefore = 1.0;
    options.secondsAfter = 1.0;
    options.showTrajectory = true;
    options.showBoundingBox = true;
    options.showCentroid = true;
    
    for (const auto& track : tracks){
        if (track.id == 3){
            auto result = exporter.exportClip(
                "data/meteor.mp4",
                "output/meteor_3.mp4",
                track,
                options
            );

            if (!result){
                std::cerr << result.error() << '\n';
            }
            else{
                std::cout << "Video exported successfully\n";
            }

            break;
        }
    }
}
