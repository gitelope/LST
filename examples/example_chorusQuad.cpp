
#include <iostream>
#include <cassert>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <delay/MultiTapDelay.hpp>
#include <math/Mixer.hpp>
#include <math/Constant.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <delay/VariableDelayTap.hpp>
#include <math/Add.hpp>
#include <delay/Chorus.hpp>
#include <delay/QuadChorus.hpp>
#include <delay/VariableQuadChorus.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include "helper_functions.hpp"

using namespace lst;

int main()
{
    Print ("VariableQuadChorus class with modulated chorus frequency");

    //////////////////////////////////////////
    const double baseDelay = 0.010; //seconds
    const double depth = 0.0015; //seconds
    const double rate = 1;
    const double wetDryMix = 0.4;
    //////////////////////////////////////////

    const double masterGain = 0.80, chorusGain = 0.90;
    const int wavetableSize = 16384;
    const int channels = 2, framesPerBuffer = 128;

    const auto interpolation = InterpolationStrategy::hermite;
    const bool antiAliasing = true;

    // input source
    const std::string soundFile ("../soundFiles/guitar.wav");
    auto sample = readFromDisk (soundFile, interpolation);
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
    AudioPlayer audio (channels, sampleRate, framesPerBuffer);
    audio.Play (graphManager, masterGain, duration);

    return 0;
}
