#include <iostream>
#include <opencv2/opencv.hpp>
#include "metrics.hpp"
#include <vector>
#include <string>

// Converts a BGR image to YUV and returns the Y (luma/brightness) channel
cv::Mat luma(const cv::Mat& bgr) {
    cv::Mat yuv;
    cv::Mat brightness;
    cv::cvtColor(bgr, yuv, cv::COLOR_BGR2YUV);
    cv::extractChannel(yuv, brightness, 0);
    return brightness;
}

// Reads every frame of a video as luma
std::vector<cv::Mat> loadLuma(const std::string& path) {
    std::vector<cv::Mat> frames;
    cv::Mat frame;
    cv::VideoCapture cap(path);
    if (!cap.isOpened()) {
        return {};
    }

    while (cap.read(frame)) {
        frames.push_back(luma(frame));
    }
    
    return frames;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: inbetween <video>\n";
        return 1;
    }
    
    std::vector<cv::Mat> lumaFrames = loadLuma(argv[1]);

    if (lumaFrames.empty()){
        std::cerr << "can't open " << argv[1] << "\n";
        return 1;
    } else {
        std::cout << lumaFrames.size() << "\n";
    }


    // TODO: load all frames as luma
    // TODO: split into kept (even) and dropped (odd)
    // TODO: guess each dropped frame with repeat
    // TODO: psnr each guess vs real, print avg + worst

}