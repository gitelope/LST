
#include "VariableChorus.h"
#include "Source.hpp"
#include <cassert>
#include "Constant.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include "LookupTable.hpp"
#include <memory>
#include <iostream>
#include <string>
#include "VariableChorusTap.h"

using std::cout;
using std::endl;

VariableChorus::VariableChorus(Source & input, Source & dryGain, Source & masterGain, size_t wavetableSize)
:mixer(masterGain)
,sampleRate(0)
{
    GenerateSineTable(wavetableSize);
    multiTapDelay.RegisterSource(&input);
    mixer.AddSource(input, dryGain);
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
    this->sampleRate = sampleRate;
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> VariableChorus::children()
{
    return {&mixer};
}
void VariableChorus::GenerateSineTable(std::size_t length)
{
    sineTable.Resize(length);
    GenerateWavetable(WaveShape::SINE, sineTable);
}
void VariableChorus::ReserveMaximumDelayInSeconds(double seconds)
{
    multiTapDelay.ReserveMaximumDelayInSeconds(seconds);
}
void VariableChorus::CreateNewTap(Source & gain, Source & baseDelay/*seconds*/, Source & depth/*seconds*/, Source & modulationRate/*Hz*/)
{
    // Can't call MultiTapDelay::ReserveMaximumDelayInSeconds
    // b/c depth and baseDelay are Sources, not doubles
    // like with chorus. Client must call
    // VariableChorus::RequestDelayLineLength which calls
    // MTD::ReportDelayInSeconds.

    chorusTaps.emplace_back(&baseDelay,
                            &depth,
                            &modulationRate,
                            &sineTable,
                            &multiTapDelay);

    mixer.AddSource(chorusTaps.back(), gain);
}
void VariableChorus::CreateNewTapWithWaveform(Source &  gain, Source & baseDelay/*seconds*/, Source & depth/*seconds*/, Source & modulationRate/*Hz*/, LookupTable & waveform)
{
    chorusTaps.emplace_back(&baseDelay,
                            &depth,
                            &modulationRate,
                            &waveform,
                            &multiTapDelay);

    mixer.AddSource(chorusTaps.back(), gain);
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