#include <iostream>
#include <opencv2/opencv.hpp>
#include "metrics.hpp"

// Converts a BGR image to YUV and returns the Y (luma/brightness) channel
cv::Mat luma(const cv::Mat& bgr) {
    cv::Mat yuv;
    cv::Mat brightness;
    cv::cvtColor(bgr, yuv, cv::COLOR_BGR2YUV);
    cv::extractChannel(yuv, brightness, 0);
    return brightness;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: inbetween <video>\n";
        return 1;
    }

    cv::VideoCapture cap(argv[1]);
    if (!cap.isOpened()) {
        std::cerr << "can't open " << argv[1] << "\n";
        return 1;
    }

    int w = (int)cap.get(cv::CAP_PROP_FRAME_WIDTH);
    int h = (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT);
    double fps = cap.get(cv::CAP_PROP_FPS);

    //count real frames
    cv::Mat frame;
    int n = 0;
    size_t frameBytes = 0;

    //TESTING
    cv::Mat first;
    cap.read(first);
    cv::Mat y = luma(first);
    std::cout << "channels: " << y.channels() << "\n";
    std::cout << "size: " << y.size() << "\n";

    while (cap.read(frame)) {
        n++;
        frameBytes = frame.total() * frame.elemSize();  //pixels * bytes per pixel
    }

    std::cout << w << "x" << h << " @ " << fps << " fps, " << n << " frames\n";
    std::cout << "raw frame: " << frameBytes << " bytes\n";
    std::cout << "raw total: " << frameBytes * n / (1024 * 1024) << " MB\n";
    return 0;
}