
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
    while (reader.read(frame)){
        
        cv::Mat mask = detector.process(frame);
        auto candidates = candidateDetector.detect(mask);


            const auto frameNo = reader.getFrameIndex();

            if (
                frameNo == 4493 ||
                frameNo == 4528 ||
                frameNo == 4610 ||
                frameNo == 4680 ||
                frameNo == 4736 ||
                frameNo == 4790
            )
            {
                cv::Mat annotatedFrame = frame.clone();

                for (const auto& candidate : candidates)
                {
                    cv::rectangle(
                        annotatedFrame,
                        candidate.boundingBox,
                        colorGreen,
                        2
                    );

                    cv::Point center = candidate.centroid;

                    cv::circle(
                        annotatedFrame,
                        center,
                        3,
                        colorRed,
                        -1
                    );
                }

                std::string index = std::to_string(frameNo);

                saveImage(
                    annotatedFrame,
                    "output/debug_frame_" + index
                );

                saveImage(
                    mask,
                    "output/debug_mask_" + index
                );

                std::cout << "Saved debug frame: "
                        << frameNo
                        << ", candidates: "
                        << candidates.size()
                        << '\n';
            }


        auto idx = std::to_string(reader.getFrameIndex());
        std::cout << "frame: "<< idx << " candidates: " << candidates.size() << '\n';
        if (!candidates.empty() && savedFrames<10){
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

    std::cout << "Elapsed time: " <<elapsedTime <<"s"<<'\n';
    std::cout << "Frames Declared: " <<frameCount <<'\n';
    std::cout << "Frames processed: " <<frameIndex <<'\n';
    std::cout << "Processing speed: " <<processingSpeed <<"frames/s" << '\n';

}
