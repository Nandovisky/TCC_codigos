#include <math.h>

double mean(const unsigned char *data, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
  		sum += data[i];    
    }
    return sum / size;
}

double variance(const unsigned char *data, double mean, int size) {
    double var = 0.0;
    for (int i = 0; i < size; ++i) {
        var += (data[i] - mean) * (data[i] - mean);
    }
    return var / size;
}

double covariance(const unsigned char *data1, double mean1, const unsigned char *data2, double mean2, int size) {
    double cov = 0.0;
    for (int i = 0; i < size; ++i) {
        cov += (data1[i] - mean1) * (data2[i] - mean2);
    }
    return cov / size;
}

double calculate_ssim(const unsigned char *img1, const unsigned char *img2, int width, int height, int channels) {
    const int size = width * height * channels;
    double mean1 = mean(img1, size);
    double mean2 = mean(img2, size);
    double var1 = variance(img1, mean1, size);
    double var2 = variance(img2, mean2, size);
    double cov12 = covariance(img1, mean1, img2, mean2, size);
    

    double C1 = 6.5025, C2 = 58.5225;
    double ssim = ((2 * mean1 * mean2 + C1) * (2 * cov12 + C2)) / ((mean1 * mean1 + mean2 * mean2 + C1) * (var1 + var2 + C2));
    return ssim;
}
