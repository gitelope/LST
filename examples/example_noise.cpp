
#include <iostream>
#include <cstddef>
#include <math/WhiteNoise.hpp>
#include <filters/LowpassFilter.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>

using namespace lst;

int main()
{
    std::cout << "\t\nlow-passed, high-quality white noise (using Mersenne Twister)\n" << std::endl;
    {
        const int sampleRate = 96000, channels = 2;
        const size_t framesPerBuffer = 256;
        const double duration = 5, masterGain = 0.80;
        const double cutoffFrequency = 1000;

        WhiteNoise whiteNoise; // high-quality Mersenne twister

        LowpassFilter lowpassedWhiteNoise(cutoffFrequency,0.9,whiteNoise);
        MonoToStereo stereoUpmix(lowpassedWhiteNoise);
        GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    return 0;
}
