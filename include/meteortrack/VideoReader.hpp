#pragma once
#include <opencv2/videoio.hpp>
#include <expected>
#include <string>
#include <cstddef>

class VideoReader{

    private:
        cv::VideoCapture capture;
        std::size_t frameIndex{0};

    public:
        std::expected<void, std::string> open(
            const std::string& path
        );
        
        bool isOpened() const;

        bool read(cv::Mat& frame);

        double getFPS() const;

        double getFrameCount() const;

        int getWidth() const;

        int getHeight() const;

        std::size_t getFrameIndex() const;

};
