#pragma once
#include <opencv2/core.hpp>

double mse(const cv::Mat& ref, const cv::Mat& test);
double psnr(const cv::Mat& ref, const cv::Mat& test);