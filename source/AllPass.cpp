
#include "AllPass.h"
#include <cassert>
#include <iostream>

using std::cout;
using std::endl;

AllPass::AllPass(double delayTime, double feedbackGain, Source & inputSignal, InterpolationStrategy interpolation)
:
delayTime(delayTime),
feedbackGain(feedbackGain),
sampleRate(0),
inputSignal(&inputSignal),
outputHistory(interpolation),
writeLocation(0)
{}

void AllPass::Render(long long time)
{
    // minimum delay time is one sample
    assert(delayTime >= 1./sampleRate);
    const double tapLengthInSamples = delayTime * sampleRate;
    
    const double h = 1 - feedbackGain*feedbackGain;
    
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
        
        const double delayOut = outputHistory.amplitudeViaSample(readLocation);
        
        output[i] = -feedbackGain*input[i] + h*delayOut;
        
        // write to table
        outputHistory.WriteSample(writeLocation++, feedbackGain * delayOut + input[i]);
        if(writeLocation >= outputHistory.size()) writeLocation -= outputHistory.size();
    }
}

std::vector<double> AllPass::out() const
{
    return output;
}
void AllPass::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    output.resize(framesPerBuffer);
    
    //prevent overlap of read and write
    //make sure delay line is big enough (assuming linear interpolation)
    outputHistory.Resize(ceil(delayTime*sampleRate+output.size()));
    ResetHistory();
}
void AllPass::ResetHistory()
{
    writeLocation=0;
    outputHistory.Reset();
}
std::vector<Source *> AllPass::children()
{
    return {inputSignal}; // not ideal
}
