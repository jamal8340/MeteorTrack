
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

    auto start = std::chrono::steady_clock::now();
    int savedFrames = 0;

    constexpr std::size_t maxCandidatesPerFrame = 10;
    std::size_t rejectedFrames = 0;

    while (reader.read(frame)){
        
        cv::Mat mask = detector.process(frame);
        auto candidates = candidateDetector.detect(mask);
        if (candidates.size() > maxCandidatesPerFrame){
            std::cout << "Frame " << reader.getFrameIndex()
          << " skipped: too many candidates.\n";
            rejectedFrames++;
            continue;
        }
        auto idx = std::to_string(reader.getFrameIndex());
        
        if (!candidates.empty() && savedFrames<10){
            std::cout << "frame: "<< idx << " candidates: " << candidates.size() << '\n';
            cv::Mat frameCopy = frame.clone();
            for(const auto& candidate : candidates){
                    cv::rectangle(frameCopy, candidate.boundingBox,colorGreen, 2 );
                    cv::Point C(candidate.centroid);
                    cv::circle(frameCopy, C, 3 ,colorRed, -1);
                    std::cout << "Area of candidate: " << candidate.area << " px^2\n";
            }

            std::string name;
            
            name = "output/frame_cand_" + idx;
            saveImage(frameCopy,name);
            name = "output/mask_cand_" + idx;
            saveImage(mask,name);

            savedFrames++;

        }
    }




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

}
