#pragma once
#include "opencv2/core.hpp"
class MotionDetector{
    private:
        cv::Mat previouslyGray;
        double threshold;
    public:
        explicit MotionDetector(double threshold = 25.0);
        cv::Mat process(const cv::Mat& frame);
        void reset();

};