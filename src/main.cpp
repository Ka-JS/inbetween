#include <iostream>
#include <opencv2/opencv.hpp>
#include "metrics.hpp"


int main(int argc, char** argv) {
    cv::Mat ref  = (cv::Mat_<uchar>(2, 3) << 10, 20, 30, 40, 50, 60);
    cv::Mat test = (cv::Mat_<uchar>(2, 3) << 12, 20, 30, 40, 45, 60);
    std::cout << "mse: " << mse(ref, test) << "\n";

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
    while (cap.read(frame)) {
        n++;
        frameBytes = frame.total() * frame.elemSize();  //pixels * bytes per pixel
    }

    std::cout << w << "x" << h << " @ " << fps << " fps, " << n << " frames\n";
    std::cout << "raw frame: " << frameBytes << " bytes\n";
    std::cout << "raw total: " << frameBytes * n / (1024 * 1024) << " MB\n";
    return 0;
}