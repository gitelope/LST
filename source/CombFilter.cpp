
#include "CombFilter.h"
#include "Source.hpp"
#include "Delay.h"
#include "Gain.h"
#include "Add.h"
#include <cassert>
#include <iostream>
#include <memory>

using std::cout;
using std::endl;

CombFilter::CombFilter(double delayTime, double feedback, Source & inputSignal, InterpolationStrategy is)
:
delayTime(delayTime),
feedbackGain(feedback),
sampleRate(0),
inputSignal(&inputSignal),
outputHistory(is),
writeLocation(0)
{}

void CombFilter::Render(long long time)
{
    // y[n] = x[n] + g * y[n-d]

    // minimum delay time is one sample
    assert(delayTime >= 1./sampleRate);
    const double tapLengthInSamples = delayTime * sampleRate;

    // read in buffer of input
    assert( inputSignal != nullptr );
    const auto input = inputSignal->out();
    for(size_t i=0; i<input.size(); ++i)
    {
        
        // read from table, multiply by gain, and add to input
        double readLocation = writeLocation - tapLengthInSamples;
        if(readLocation < 0) readLocation += outputHistory.size();
        assert(readLocation >= 0);
        assert(readLocation < outputHistory.size());
        output[i] = input[i] + feedbackGain * outputHistory.amplitudeViaSample(readLocation);
        
        // write to table
        outputHistory.WriteSample(writeLocation++, output[i]);
        if(writeLocation >= outputHistory.size()) writeLocation -= outputHistory.size();
    }
}
std::vector<double> CombFilter::out() const
{
    return output;
}
void CombFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    output.resize(framesPerBuffer);

    //prevent overlap of read and write
    //make sure delay line is big enough (assuming linear interpolation)
    outputHistory.Resize(ceil(delayTime*sampleRate+output.size()));
    ResetHistory();
}
void CombFilter::ResetHistory()
{
    writeLocation=0;
    outputHistory.Reset();
}
std::vector<Source *> CombFilter::children()
{
    return {inputSignal};
}
