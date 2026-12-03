#include "metrics.hpp"
#include <cmath>
#include <limits>

// Mean Squared Error for image reference and test
double mse(const cv::Mat& ref, const cv::Mat& test){
    double sum = 0.0;

    for (int y = 0; y < ref.rows; y++) {
        for (int x = 0; x < ref.cols; x++) {
            int diff = ref.at<uchar>(y, x) - test.at<uchar>(y, x);
            sum += diff * diff;
        }
    }
    return (sum / (ref.rows*ref.cols));

}


double psnr(const cv::Mat& ref, const cv::Mat& test){


}