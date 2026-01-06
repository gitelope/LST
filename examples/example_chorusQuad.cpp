
#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/delay/Chorus.hpp>
#include <LST/delay/QuadChorus.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/delay/VariableDelayTap.hpp>
#include <LST/delay/VariableQuadChorus.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/Add.hpp>
#include <LST/math/Constant.hpp>
#include <LST/math/Mixer.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

#include <cassert>
#include <iostream>

using namespace lst;

int main()
{
    Print ("VariableQuadChorus class");

    //////////////////////////////////////////
    const double baseDelay = 0.010; //seconds
    const double depth = 0.0015; //seconds
    const double rate = 1;
    const double wetDryMix = 0.4;
    //////////////////////////////////////////

    const double masterGain = 0.95, chorusGain = 1;
    const int wavetableSize = 16384;
    const int channels = 2, framesPerBuffer = 128;

    const auto interpolation = InterpolationStrategy::hermite;
    const bool antiAliasing = true;

    // input source
    const std::string soundFile ("../../../examples/soundFiles/guitar.wav");
    auto sample = readMono (soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    const double loopDuration = sample.size() / sampleRate;
    const double duration = loopDuration;
    TabPlay looper (sample, true); //true for looping

    // constant chorus parameter streams
    Constant constantChorusGain (chorusGain);
    Constant constantWetDryMix (wetDryMix);
    Constant constantBaseDelay (baseDelay);
    Constant constantDepth (depth);
    Constant constantRate (rate);

    const double baseDelayMax = constantBaseDelay.value();
    const double depthMax = constantDepth.value();
    const double rateMax = constantRate.value();

    assert (depth <= baseDelay);

    VariableQuadChorus chorus (looper, constantBaseDelay, constantDepth,
                               constantRate, constantWetDryMix, constantChorusGain,
                               baseDelayMax, depthMax, rateMax,
                               wavetableSize, interpolation, interpolation, antiAliasing);

    MonoToStereo stereoUpmix (chorus);
    GraphManager graphManager (stereoUpmix);

    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    Play (graphManager, masterGain, duration, channels);

    return 0;
}
