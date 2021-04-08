
#include "ChorusTap.hpp"
#include <string>
#include <cassert>

//make use of gain in chorus tap

namespace lst
{

ChorusTap::ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, LookupTable & waveform, MultiTapDelay & multitap)
:
sampleRate(0),
multiTapDelay(multitap),
modulator(chorusDepth,modulationFrequency,waveform),
baseTapLengthInSeconds(baseDelay),
modulatedTapLengthInSeconds(baseTapLengthInSeconds, modulator),
variableDelayTap(multiTapDelay, modulatedTapLengthInSeconds)
{
    assert(chorusDepth<=baseDelay);
    multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay+chorusDepth);
}
void ChorusTap::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    outputBuffer = variableDelayTap.out();
}

std::vector<double> ChorusTap::out() const
{
    return outputBuffer;
}
void ChorusTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    // max delay = base delay + chorus depth
    multiTapDelay.ReserveMaximumDelayInSeconds(baseTapLengthInSeconds.value() + modulator.gain());
    
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> ChorusTap::children()
{
    return {&variableDelayTap};
}

std::string ChorusTap::serialized() const
{
    using std::to_string;
    std::string output = "ChorusTap:";
    output.append(" depth = ");
    output.append(to_string(modulator.gain()));
    output.append(" base delay = ");
    output.append(to_string(baseTapLengthInSeconds.value()));
    output.append(" freq = ");
    output.append(to_string(modulator.frequency()));
    output.append("\n");
    return output;
}
    
} // namespace lst
