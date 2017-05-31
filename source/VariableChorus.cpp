
#include "VariableChorus.h"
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
#include "VariableChorusTap.h"

using std::cout;
using std::endl;

VariableChorus::VariableChorus(double lowestFrequency)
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
void VariableChorus::SetMasterGain(Source * masterGain)
{
    assert(masterGain != nullptr);
    mixer.SetMasterGain(masterGain);
}
void VariableChorus::Render( long long time )
{
    outputBuffer = mixer.out();
}
std::vector<double> VariableChorus::out() const
{
    return outputBuffer;
}
void VariableChorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    SetSampleRate(sampleRate);
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> VariableChorus::children()
{
    return {&mixer};
}
void VariableChorus::GenerateSineTable(std::size_t length)
{
    sineTable.Resize(length);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
}
void VariableChorus::SetSampleRate(double newSampleRate)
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
void VariableChorus::SetInput(Source * input)
{
    assert(input != nullptr);
    multiTapDelay.RegisterSource(input);
}
void VariableChorus::ReserveMaximumDelayInSeconds(double seconds)
{
    multiTapDelay.ReserveMaximumDelayInSeconds(seconds);
}
void VariableChorus::CreateNewTap(Source * gain, Source * baseDelay/*seconds*/, Source * depth/*seconds*/, Source * modulationRate/*Hz*/)
{
    //preconditions
    assert(gain != nullptr);
    assert(baseDelay != nullptr);
    assert(depth != nullptr);
    assert(modulationRate != nullptr);

    // Can't call MultiTapDelay::ReserveMaximumDelayInSeconds
    // b/c depth and baseDelay are Sources, not doubles
    // like with chorus. Client must call
    // VariableChorus::RequestDelayLineLength which calls
    // MTD::ReportDelayInSeconds.

    chorusTaps.emplace_back(baseDelay,
                            depth,
                            modulationRate,
                            &sineTable,
                            &multiTapDelay);

    mixer.AddSource(&chorusTaps.back(),gain);
}
void VariableChorus::CreateNewTapWithWaveform(Source *  gain, Source * baseDelay/*seconds*/, Source * depth/*seconds*/, Source * modulationRate/*Hz*/, LookupTable * waveform)
{
    //preconditions
    assert(gain != nullptr);
    assert(baseDelay != nullptr);
    assert(depth != nullptr);
    assert(modulationRate != nullptr);
    assert(waveform != nullptr);

    chorusTaps.emplace_back(baseDelay,
                            depth,
                            modulationRate,
                            waveform,
                            &multiTapDelay);

    mixer.AddSource(&chorusTaps.back(),gain);
}
void VariableChorus::SetTapGain(std::size_t tapNumber, Source * gain)
{
    assert(tapNumber<=chorusTaps.size());
    mixer.SetChannelGain(tapNumber, gain);
}
void VariableChorus::SetTapDelay(std::size_t tapNumber, Source * delay)
{
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber].SetBaseDelay(delay);
}
void VariableChorus::SetTapDepth(std::size_t tapNumber, Source * depth)
{
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber].SetDepth(depth);
}
void VariableChorus::SetTapFrequency(std::size_t tapNumber, Source * frequency){
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber].SetFrequency(frequency);
}
void VariableChorus::SetTap(std::size_t tapNumber, Source * gain, Source * delay, Source * depth, Source * frequency)
{
    assert(tapNumber<=chorusTaps.size());
    mixer.SetChannelGain(tapNumber, gain);
    chorusTaps[tapNumber].Set(delay, depth, frequency);
}
void VariableChorus::ResetHistory()
{
    multiTapDelay.Reset();
}
std::string VariableChorus::serialized() const
{
    std::string output = "VariableChorus\n";
    std::size_t i = 0;
    for(auto const & eachTap : chorusTaps)
    {
        output.append(std::to_string(i++)+" ");
        output.append(eachTap.serialized());
    }
    return output;
}