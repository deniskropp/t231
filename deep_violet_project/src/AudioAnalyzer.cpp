#include "AudioAnalyzer.h"
#include <cmath>
#include <algorithm>

AudioAnalyzer::AudioAnalyzer(int size) : size(size) {
    cfg = kiss_fft_alloc(size, 0, nullptr, nullptr);
    magnitudes.resize(size / 2 + 1, 0.0f);
}

void AudioAnalyzer::processBuffer(const float* pcm) {
    std::vector<kiss_fft_cpx> in(size);
    std::vector<kiss_fft_cpx> out(size);

    for (int i = 0; i < size; ++i) {
        in[i].r = pcm[i];
        in[i].i = 0.0f;
    }

    kiss_fft(cfg, in.data(), out.data());

    for (int i = 0; i <= size / 2; ++i) {
        float mag = std::sqrt(out[i].r * out[i].r + out[i].i * out[i].i);
        // Simple smoothing and normalization
        magnitudes[i] = magnitudes[i] * 0.8f + (mag / (size / 2.0f)) * 0.2f;
    }
}
