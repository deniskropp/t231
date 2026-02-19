#pragma once
#include <pipewire/pipewire.h>

class AudioAnalyzer;
class PipeWireTap {
public:
    PipeWireTap(AudioAnalyzer* analyzer);
    void start();
private:
    struct pw_main_loop *loop;
    struct pw_stream *stream;
    AudioAnalyzer* analyzer;
};
