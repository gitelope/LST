
#include "VariableChorusTap.h"
#include "VariableLookupOscillator.h"
#include "Source.hpp"
#include <iostream>

using std::cout;
using std::endl;

//pass in max delay time in seconds?
VariableChorusTap::VariableChorusTap(Source & baseDelay, Source & depth, Source & modulationRate, LookupTable & waveform, MultiTapDelay & multitap)
:
modulator(&depth,&modulationRate,&waveform),
multiTapDelay(&multitap),
modulatedTapLengthInSeconds(&baseDelay,&modulator),
variableDelayTap(*multiTapDelay,modulatedTapLengthInSeconds)
{}

void VariableChorusTap::Render(long long time)
{
    outputBuffer = variableDelayTap.out();
}

std::vector<double> VariableChorusTap::out() const
{
    return outputBuffer;
}

std::vector<Source *> VariableChorusTap::children()
{
    return {&variableDelayTap};
}

void VariableChorusTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
}
void VariableChorusTap::SetMaximumDelayInSeconds(double delayTime)
{
    assert(multiTapDelay!=nullptr);
    multiTapDelay->ReserveMaximumDelayInSeconds(delayTime);
}

// in order to implement serialized for this,
// would probably need to put it in Source.

/*
std::string VariableChorusTap::serialized() const
{
    // these values are not known
    using std::to_string;
    std::string output = "VariableChorusTap";
    output.append(" depth = ");
    output.append(to_string(depth()));
    output.append(" delay = ");
    output.append(to_string(delay()));
    output.append(" freq = ");
    //output.append(to_string(frequency()));
    output.append("\n");
    return output;
}
 */
