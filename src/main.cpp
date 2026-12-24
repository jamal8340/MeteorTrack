
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <boost/version.hpp>
#include <string>
#include <expected>

const cv::Scalar colorBlack(0,0,0);
const cv::Scalar colorWhite(255,255,255);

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
    

    auto loadedImage = loadImage("data/meteor.jpg");
    if (!loadedImage.has_value()){
        std::cerr << loadedImage.error();
        return 1; 
    }
    cv::Mat image2 = loadedImage.value();
    showImageInfo(image2);
    showBrightnessInfo(image2);
    auto mask = createBrightnessMask(image2);
    std::cout <<"Number of pixels brighter than threshold: " << cv::countNonZero(mask) << std::endl;
    
    return saveImage(mask, "output/mask");
}
