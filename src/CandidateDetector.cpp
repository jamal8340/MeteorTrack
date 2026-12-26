#include <opencv2/imgproc.hpp>
#include <opencv2/geometry.hpp>
#include "meteortrack/CandidateDetector.hpp"
#include <algorithm>
#include <cmath>

CandidateDetector::CandidateDetector(int minArea):minArea(minArea){}

std::vector<Candidate> CandidateDetector::detect(const cv::Mat& mask, const cv::Mat& frame) const{
    std::vector<Candidate> candidates;

    cv::Mat labels;
    cv::Mat stats;
    cv::Mat centroids;
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

    int count = cv::connectedComponentsWithStats(
        mask,labels,stats,centroids,8,CV_32S
    );
  
    for (int i=1;i<count;i++){
        auto area = stats.at<int>(i,4);
        if (area < minArea){
            continue;
        }
        auto x = stats.at<int>(i,0);
        auto y = stats.at<int>(i,1);
        auto width = stats.at<int>(i,2);
        auto height = stats.at<int>(i,3);
        
        double centerX = centroids.at<double>(i, 0);
        double centerY = centroids.at<double>(i, 1);
        cv::Point2d center(centerX, centerY);
        
        cv::Mat componentMask = (labels==i);
        std::vector<cv::Point> componentPos;
        cv::findNonZero(componentMask, componentPos);
        cv::RotatedRect rotatedBox = cv::minAreaRect(componentPos);
        double majorAxis = std::max(rotatedBox.size.width, rotatedBox.size.height);
        double minorAxis = std::min(rotatedBox.size.width, rotatedBox.size.height);
        double elongation = majorAxis / std::max(minorAxis, 1.0);
        double angle = rotatedBox.angle;

        if (rotatedBox.size.height > rotatedBox.size.width)
        {
            angle += 90.0;
        }

        angle = std::fmod(angle, 180.0);

        if (angle < 0.0)
        {
            angle += 180.0;
        }

        auto rect = cv::Rect(x, y, width, height);
        double meanBrightness = cv::mean(gray(rect), componentMask(rect))[0];
        double maxBrightness;
        cv::minMaxLoc(gray(rect), nullptr, &maxBrightness,
              nullptr, nullptr, componentMask(rect));
        double totalBrightness = meanBrightness * area;
        Candidate candidate{area, rect, center, rotatedBox, majorAxis, minorAxis, elongation, angle, meanBrightness, maxBrightness, totalBrightness};
        
        candidates.push_back(candidate);
    }
    return candidates;
};