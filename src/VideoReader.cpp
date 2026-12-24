#include "meteortrack/VideoReader.hpp"

double VideoReader::getFPS() const
{
    return capture.get(cv::CAP_PROP_FPS);
}

double VideoReader::getFrameCount() const
{
    auto result = capture.get(cv::CAP_PROP_FRAME_COUNT);
    if (result < 0){
        return -1;
    }
    return result;
}

int VideoReader::getWidth() const
{
    return static_cast<int>(capture.get(cv::CAP_PROP_FRAME_WIDTH));
}

int VideoReader::getHeight() const
{
    return static_cast<int>(capture.get(cv::CAP_PROP_FRAME_HEIGHT));
}

std::expected<void, std::string> VideoReader::open(const std::string& path)
{
    frameIndex = 0;
    if (capture.open(path)){
         return {};
    }
    return std::unexpected("Cannot open video {" + path + "}!\n") ;

}

bool VideoReader::isOpened() const{
    return capture.isOpened();
}

bool VideoReader::read(cv::Mat& frame){
    if (!capture.read(frame)){
        return false;
    }
    frameIndex++;
    return true;
}

std::size_t VideoReader::getFrameIndex() const{
    return frameIndex; 
}

