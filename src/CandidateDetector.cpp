#include <opencv2/imgproc.hpp>
#include "meteortrack/CandidateDetector.hpp"

CandidateDetector::CandidateDetector(int minArea):minArea(minArea){}

std::vector<Candidate> CandidateDetector::detect(const cv::Mat& mask) const{
    std::vector<Candidate> candidates;

    cv::Mat labels;
    cv::Mat stats;
    cv::Mat centroids;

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
        
        auto rect = cv::Rect(x, y, width, height);
        Candidate candidate{area, rect, center};
        candidates.push_back(candidate);
    }
    return candidates;
};