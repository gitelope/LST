
#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "MonoToStereo.h"
#include "Audio.h"
#include "LowpassFilter.h"
#include "WhiteNoise.h"
#include "GraphManager.hpp"

int main()
{
    std::cout << "\t\nlow-passed high-quality white noise (using Mersenne Twister)\n" << std::endl;
    {
        const int sampleRate = 96000, channels = 2;
        const size_t framesPerBuffer = 256;
        const double duration = 5, masterGain = 0.80;
        const double cutoffFrequency = 1000;

        //mersenne twister white noise
        SharedSource whiteNoise = std::make_shared<WhiteNoise>();

        SharedSource lowpassedWhiteNoise
        = std::make_shared<LowpassFilter>(cutoffFrequency,0.9,whiteNoise);

        SharedSource monoToStereo
        = std::make_shared<MonoToStereo>(lowpassedWhiteNoise);

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    return 0;
}