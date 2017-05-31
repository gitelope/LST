
#include "Chorus.h"
#include "Source.hpp"
#include <cassert>
#include "Constant.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include "WaveformGenerator.h"
#include <memory>
#include <iostream>
#include <string>
#include "ChorusTap.h"

using std::cout;
using std::endl;

Chorus::Chorus(double lowestFrequency)
:
sampleRate(0),
lowestFrequency(lowestFrequency)
{
    assert (lowestFrequency!=0);

    //indicate lowest frequency expected so that
    //sine table is sampled at one table sample
    //per output sample at that frequency
    
    //total samples = sr * period = sr / f
}
void Chorus::SetMasterGain(double masterGain)
{
    mixer.SetMasterGain(masterGain);
}
std::vector<double> Chorus::out() const
{
    return outputBuffer;
}
void Chorus::Render(long long time)
{
    outputBuffer = mixer.out();
}
void Chorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    SetSampleRate(sampleRate);
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> Chorus::children()
{
    return {&mixer};
    // everything else is grand-children and great-grandchildren
}
void Chorus::GenerateSineTable(std::size_t length)
{
    sineTable.Resize(length);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
}
void Chorus::SetSampleRate(double newSampleRate)
{
    if(newSampleRate!=sampleRate)
    {
        sampleRate=newSampleRate;
        //total samples = sr * period = sr / f
        assert(lowestFrequency!=0);
        const std::size_t tableSize = ceil(sampleRate/lowestFrequency);
        GenerateSineTable(tableSize);
    }
}
void Chorus::RegisterInput(Source * input)
{
    multiTapDelay.RegisterSource(input);
}
void Chorus::ReserveMaximumDelayInSeconds(double seconds)
{
    multiTapDelay.ReserveMaximumDelayInSeconds(seconds);
}
void Chorus::CreateNewTap(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/)
{
    //preconditions
    assert(chorusDepth<=baseDelay);

    multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay+chorusDepth);

    chorusTaps.emplace_back(baseDelay,
                            chorusDepth,
                            modulationFrequency,
                            &sineTable,
                            &multiTapDelay);
    mixer.AddSource(&chorusTaps.back(),gain);
}
void Chorus::CreateNewTapWithWaveform(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/, LookupTable * waveform)
{
    //preconditions
    assert(waveform!=nullptr);
    assert(chorusDepth<=baseDelay);

    multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay+chorusDepth);

    chorusTaps.emplace_back(baseDelay,
                            chorusDepth,
                            modulationFrequency,
                            waveform,
                            &multiTapDelay);

    mixer.AddSource(&chorusTaps.back(),gain);
}
void Chorus::SetTapGain(std::size_t tapNumber, double gain)
{
    assert(tapNumber<=chorusTaps.size());
    mixer.SetChannelGain(tapNumber, gain);
}
void Chorus::SetTapDelay(std::size_t tapNumber, double delay)
{
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber].SetDelay(delay);
}
void Chorus::SetTapDepth(std::size_t tapNumber, double depth)
{
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber].SetDepth(depth);
}
void Chorus::SetTapFrequency(std::size_t tapNumber, double frequency)
{
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber].SetFrequency(frequency);
}
void Chorus::SetTap(std::size_t tapNumber, double gain, double delay, double depth, double frequency)
{
    assert(tapNumber<=chorusTaps.size());
    mixer.SetChannelGain(tapNumber, gain);
    chorusTaps[tapNumber].Set(delay, depth, frequency);
}
void Chorus::ResetHistory()
{
    multiTapDelay.Reset();  //  <---------------
}
std::string Chorus::serialized() const
{
    std::string output = "Chorus\n";
    std::size_t i = 0;
    for(auto const & eachTap : chorusTaps)
    {
        output.append(std::to_string(i++)+" ");
        output.append(eachTap.serialized());
    }
    return output;
}