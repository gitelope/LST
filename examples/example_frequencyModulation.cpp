
#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
#include "AudioPlayer.hpp"
#include "LookupTable.hpp"
#include "LookupOscillator.hpp"
#include "LookupOscillator2.hpp"
#include "Constant.hpp"
#include "Add.hpp"
#include "Multiply.hpp"
#include "MonoToStereo.hpp"
#include "GraphManager.hpp"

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
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;

    // simple FM modulation
    LookupTable sineTable(tableSize, interpolation);
    GenerateWavetable(WaveShape::SINE,sineTable);
    Constant Fc(carrierFrequency);
    LookupOscillator modulator(depth,modulationFrequency,sineTable);
    Add modulatedFrequency(Fc,modulator);
    LookupOscillator2 FM(amp,modulatedFrequency,sineTable);

    MonoToStereo monoToStereo(FM);
    GraphManager graphManager(monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    AudioPlayer audio;
    audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    
    return 0;
}
