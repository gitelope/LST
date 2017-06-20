
#include "QuadChorus.h"

#include <cassert>
#include <memory>
#include <iostream>

#include "WaveformGenerator.h"

using std::cout;
using std::endl;

QuadChorus::QuadChorus(size_t wavetableSize)
:
chorus(wavetableSize),
delay(0),
depth(0)
{
    
    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?

    //initialize chorus

    //dry tap
    //gain, baseDelay(s), depth(s), frequency
    chorus.CreateNewTap(1.0, 0, 0, 0);
    
    //chorus taps
    const std::vector<WaveformGenerator::Shapes> waveShapes =
    {
        WaveformGenerator::Shapes::SINE,
        WaveformGenerator::Shapes::INVERTED_SINE,
        WaveformGenerator::Shapes::COSINE,
        WaveformGenerator::Shapes::INVERTED_COSINE
    };

    for(WaveformGenerator::Shapes eachWaveShape : waveShapes)
    {
        waveforms.emplace_back(wavetableSize);
        WaveformGenerator::Generate(eachWaveShape, waveforms.back());
        chorus.CreateNewTapWithWaveform(0, 0,  0,  0, &waveforms.back());
    }

    //these are old comments but not a bad idea to apply to custom waveforms (default sine with AddNewTap()). same thing with Chorus::AddNewTapWithWaveform()
}

void QuadChorus::Render(long long time)
{
    outputBuffer = chorus.out();
}

std::vector<double> QuadChorus::out() const
{
    return outputBuffer;
}

void QuadChorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    // good place to set sine table size according to lowestFreq (passed into  ctor) and sampleRate (available here) 
    outputBuffer.resize(framesPerBuffer);
}

std::vector<Source *> QuadChorus::children()
{
    return {&chorus};
}

void QuadChorus::RegisterInput(Source * input)
{
    chorus.RegisterInput(input);
}
void QuadChorus::Set(double gain, double baseDelay, double depth, double frequency, double mix)
{
    SetGain(gain);
    SetBaseDelay(baseDelay);
    SetDepth(depth);
    SetRate(frequency);
    SetWetDryMix(mix);
}
void QuadChorus::SetGain(double masterGain)
{
    chorus.SetMasterGain(masterGain);
}
void QuadChorus::SetWetDryMix(double mix)
{
    assert(mix <= 1);
    assert(mix >= 0);
    
    chorus.SetTapGain(0, 1. - mix); //dry tap
    
    //chorus taps
    const double wetGain = (mix) / numTaps;
    for(int n = 1; n <= numTaps; n++){
        chorus.SetTapGain(n, wetGain);
    }
}
void QuadChorus::SetDepth(double depth)
{
    this->depth = depth;
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++)
    {
        chorus.SetTapDepth(n, this->depth);
    }
    chorus.ReserveMaximumDelayInSeconds(delay + depth);
}
void QuadChorus::SetRate(double frequency)
{
    for(int n = 1; n <= numTaps; n++)
    {
        chorus.SetTapFrequency(n, frequency);
    }
}
void QuadChorus::SetBaseDelay(double delay)
{
    this->delay = delay;
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++)
    {
        chorus.SetTapDelay(n, delay);
    }
    chorus.ReserveMaximumDelayInSeconds(delay + depth);
}
