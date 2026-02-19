#pragma once
#include <vector>
#include <kiss_fft.h>

class AudioAnalyzer {
public:
    AudioAnalyzer(int size = 1024);
    void processBuffer(const float* pcm);
    const std::vector<float>& getMagnitudes() { return magnitudes; }
private:
    int size;
    kiss_fft_cfg cfg;
    std::vector<float> magnitudes;
};
