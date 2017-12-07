
#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "LowpassFilter.hpp
#include "WhiteNoise.hpp"
#include "GraphManager.hpp"

int main()
{
    std::cout << "\t\nlow-passed high-quality white noise (using Mersenne Twister)\n" << std::endl;
    {
        const int sampleRate = 96000, channels = 2;
        const size_t framesPerBuffer = 256;
        const double duration = 5, masterGain = 0.80;
        const double cutoffFrequency = 1000;

        WhiteNoise whiteNoise; // high-quality Mersenne twister
        LowpassFilter lowpassedWhiteNoise(cutoffFrequency,0.9,whiteNoise);

        MonoToStereo monoToStereo(lowpassedWhiteNoise);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    return 0;
}