
#include <iostream>
#include <cstddef>
#include "lst/WhiteNoise.hpp"
#include "lst/LowpassFilter.hpp"
#include "lst/MonoToStereo.hpp"
#include "lst/AudioPlayer.hpp"
#include "lst/GraphManager.hpp"

int main()
{
    std::cout << "\t\nlow-passed high-quality white noise (using Mersenne Twister)\n" << std::endl;
    {
        const int sampleRate = 96000, channels = 2;
        const size_t framesPerBuffer = 256;
        const double duration = 5, masterGain = 0.80;
        const double cutoffFrequency = 1000;

        lst::WhiteNoise whiteNoise; // high-quality Mersenne twister

        lst::LowpassFilter lowpassedWhiteNoise(cutoffFrequency,0.9,whiteNoise);
        lst::MonoToStereo stereoUpmix(lowpassedWhiteNoise);
        lst::GraphManager graphManager(stereoUpmix);
        
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    return 0;
}