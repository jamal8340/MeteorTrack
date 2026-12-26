#pragma once
#include <opencv2/core.hpp>
#include <vector>

struct Candidate{
    int area{};
    cv::Rect boundingBox;
    cv::Point2d centroid;
    cv::RotatedRect rotatedBox;
    double majorAxis{};
    double minorAxis{};
    double elongation{};
    double angle{};
    double meanBrightness{};
    double maxBrightness{};
    double totalBrightness{};
};

class CandidateDetector{
    private:
        int minArea;
    public:
        explicit CandidateDetector(int minArea = 20);
        std::vector<Candidate> detect(
            const cv::Mat& mask,
            const cv::Mat& frame
        ) const;
};