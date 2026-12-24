#include "meteortrack/MotionDetector.hpp"
#include "opencv2/imgproc.hpp"

MotionDetector::MotionDetector(double threshold):threshold(threshold){};

cv::Mat MotionDetector::process(const cv::Mat& frame){
    cv::Mat currentGray ;
    cv::cvtColor(frame, currentGray, cv::COLOR_BGR2GRAY);

    if (previouslyGray.empty()){
        previouslyGray = currentGray.clone();
        cv::Size size = currentGray.size();
        cv::Mat blackImage = cv::Mat::zeros(size, CV_8UC1);
        return blackImage;
    }

    cv::Mat difference; 
    cv::subtract(currentGray, previouslyGray, difference);
    
    cv::Mat mask;
    cv::threshold(difference,mask,threshold,255,cv::THRESH_BINARY);

    previouslyGray = currentGray.clone();
    return mask;

};

void MotionDetector::reset(){
    previouslyGray.release();
}