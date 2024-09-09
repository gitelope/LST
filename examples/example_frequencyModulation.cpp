
#include <iostream>
#include <vector>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <sampling/table lookup/LookupOscillator2.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

using namespace lst;

int main()
{
    // is this bandlimited?
    std::cout << "\n\tfrequency modulation\n" << std::endl;
    const double carrierFrequency = 330, modulationFrequency = 110;
    const double depth = 340.0, amp = 1.0;

    const double sampleRate = 96000;
    const unsigned int channels = 2;
    const size_t framesPerBuffer = 256, tableSize = 4096;
    const double duration = 2, masterGain = 0.30;
    const auto interpolation = InterpolationStrategy::hermite;

    // simple FM modulation
    LookupTable sineTable(tableSize, interpolation);
    GenerateWavetable(WaveShape::SINE,sineTable);
    Constant Fc(carrierFrequency);
    LookupOscillator modulator(depth,modulationFrequency,sineTable);
    Add modulatedFrequency(Fc,modulator);

    LookupOscillator2 FM(amp,modulatedFrequency,sineTable);
    MonoToStereo stereoUpmix(FM);
    GraphManager graphManager(stereoUpmix);

    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    AudioPlayer audio(channels, sampleRate, framesPerBuffer);
    audio.Play(graphManager, masterGain, duration);

    return 0;
}
