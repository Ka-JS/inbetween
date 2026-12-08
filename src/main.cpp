#include <iostream>
#include <opencv2/opencv.hpp>
#include "metrics.hpp"
#include <vector>
#include <string>
#include <algorithm>
#include <limits>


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


    // Turn video frames into luma frames, handle no path error
    std::vector<cv::Mat> lumaFrames = loadLuma(argv[1]);

    if (lumaFrames.empty()){
        std::cerr << "can't open " << argv[1] << "\n";
        return 1;
    }

    std::cout << lumaFrames.size() << "\n";


    // Split into kept (even = input) and dropped (odd = answers)
    std::vector<cv::Mat> kept;
    std::vector<cv::Mat> dropped;

    for (size_t i = 0; i < lumaFrames.size(); i++) {
        if (i % 2 == 0) {
            kept.push_back(lumaFrames[i]);
        } else if (i + 1 < lumaFrames.size()) { //blend method needs both neighbours
            dropped.push_back(lumaFrames[i]);
        }
    }

    std::cout << "kept: " << kept.size() << "\n";
    std::cout << "dropped: " << dropped.size() << "\n";


    // Guess each dropped frame with repeat
    std::vector<cv::Mat> guesses;
    for (size_t k = 0; k < dropped.size(); k++) {
        guesses.push_back(kept[k].clone()); //clone() to produces a new frame (make timing fair later)
    }
    std::cout << guesses.size() << "\n";


    // PSNR each guess vs real, print avg + worst
    // TODO: identical frames give inf psnr, breaks average
    double lowest = std::numeric_limits<double>::infinity();
    double sum = 0.0;

    for (size_t k = 0; k < dropped.size(); k++) {
        double score = psnr(dropped[k], guesses[k]);
        if(lowest > score){
            lowest = score;
        }
        sum += score;
    }
    double average = sum/dropped.size();

    std::cout << "repeat: avg " << average << " dB, worst " << lowest << " dB\n";
    

    return 0;
}