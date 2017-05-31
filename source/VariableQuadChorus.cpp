
#include "VariableQuadChorus.h"

#include <cassert>
#include <memory>
#include <iostream>

#include "Source.hpp"
#include "Constant.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "Subtract.h"
#include "Multiply.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include "WaveformGenerator.h"
#include "ChorusTap.h"
#include "Chorus.h"
#include "Sine.hpp"
#include "Cosine.hpp"

using std::cout;
using std::endl;

VariableQuadChorus::VariableQuadChorus(double lowestFrequency)
:
chorus(lowestFrequency),
zero(0),
one(1),
piOverTwo(M_PI_2),
// ** 1/numTaps leaves the wet signal a bit quiet so I multiply by 2 **
dryGain(&normalizedMix),
sine(&normalizedMix),
multiplier(2./numTaps),
wetGain(&sine, &multiplier)
{
    // Would be nice not to have to choose table size before PrepareToPlay.
    // I could use sample rate and lowest frequency to determine tableSize.
    // Currently, the value of lowestFrequency is not being used.
    assert (lowestFrequency!=0);
    // why not have total samples = sr * period = sr / f ?
    const size_t tableSize = 4096;

    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?

    //dry tap
    //gain, baseDelay(s), depth(s), frequency
    chorus.CreateNewTap(&one, &zero, &zero, &zero);
    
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
        // this class needs to own these classes.
        lookupTables.emplace_back(tableSize);
        WaveformGenerator::Generate(eachWaveShape, lookupTables.back());
        chorus.CreateNewTapWithWaveform(&zero, &zero, &zero, &zero, &lookupTables.back());
    }
    
    //these are old comments but not a bad idea to apply to custom waveforms (default sine with AddNewTap()). same thing with Chorus::AddNewTapWithWaveform()
    
    //resolution should be adjusted
    
    //indicate lowest frequency expected so that
    //sine table is sampled at one table sample
    //per output sample at that frequency
    
    //total samples = sr * period = sr / f
    
    // dry tap
    chorus.SetTapGain(0, &dryGain);
    
    // 4 chorus taps
    for(int tap = 1; tap <= numTaps; ++tap)
    {
        chorus.SetTapGain(tap, &wetGain);
    }

}
void VariableQuadChorus::Render( long long time )
{
    outputBuffer = chorus.out();
}
std::vector<double> VariableQuadChorus::out() const
{
    return outputBuffer;
}
void VariableQuadChorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> VariableQuadChorus::children()
{
    return {&chorus};
}

void VariableQuadChorus::SetInput(Source * input)
{
    assert(input!=nullptr);
    chorus.SetInput(input);
}
void VariableQuadChorus::SetMasterGain(Source * masterGain)
{
    assert(masterGain != nullptr);
    chorus.SetMasterGain(masterGain);
}
void VariableQuadChorus::SetWetDryMix(Source * mix)
{
    assert(mix != nullptr);

    // constant-power crossfade:
    normalizedMix = Multiply(mix,&piOverTwo);

}
void VariableQuadChorus::SetDepth(Source * depth)
{
    assert( depth!=nullptr );
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++)
    {
        chorus.SetTapDepth(n, depth);
    }
}
void VariableQuadChorus::SetRate(Source * frequency)
{
    assert( frequency != nullptr );
    for(int n = 1; n <= numTaps; n++)
    {
        chorus.SetTapFrequency(n, frequency);
    }
}
void VariableQuadChorus::SetBaseDelay(Source * delay)
{
    assert( delay != nullptr );
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++)
    {
        chorus.SetTapDelay(n, delay);
    }
}
void VariableQuadChorus::ReserveMaximumDelayInSeconds(double seconds)
{
    chorus.ReserveMaximumDelayInSeconds(seconds);
}
//void VariableQuadChorus::ResetHistory()
//{
//    currentTimeInSamples = -1;
//}
