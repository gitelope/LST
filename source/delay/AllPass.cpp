
#include "AllPass.hpp"
#include <cassert>

namespace lst
{

AllPass::AllPass (double delayTime,
                  double feedbackGain,
                  Source & inputSignal,
                  InterpolationStrategy interpolation)
:delayTime (delayTime)
,feedbackGain (feedbackGain)
,inputSignal (inputSignal)
,outputHistory (interpolation)
,interpolationStrategy (interpolation)
{}

void AllPass::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= output.size());
    const double h = 1 - feedbackGain*feedbackGain;
    
    // read in buffer of input
    const auto input = inputSignal.out();
    assert (input.size() == output.size());
    for(size_t i=0; i<samplesRequested; ++i)
    {
        // read from table, multiply by gain, and add to input
        double readLocation = writeLocation - tapLengthInSamples;
        if (readLocation < 0) readLocation += outputHistory.size();
        assert(readLocation >= 0);
        assert(readLocation < outputHistory.size());
        
        const double delayOut = outputHistory.amplitudeViaSample (readLocation);
        
        output[i] = -feedbackGain * input[i] + h * delayOut;
        
        // write to table
        outputHistory.WriteSample (writeLocation++, feedbackGain * delayOut + input[i]);
        if (writeLocation >= outputHistory.size()) writeLocation -= outputHistory.size();
    }
}

std::vector<double> AllPass::out() const
{
    return output;
}
void AllPass::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    tapLengthInSamples = delayTime * sampleRate;

    // Minimum delay time is one sample.
    assert (sampleRate > 0);
    assert (delayTime >= 1./sampleRate);
    output.resize (framesPerBuffer);
    
    // Prevent overlap of read and write.
    // Make sure delay line is big enough (assuming linear interpolation).
    // Will need to add support for other strategies.
    assert (interpolationStrategy == InterpolationStrategy::linear);
    if (interpolationStrategy == InterpolationStrategy::linear)
    {
        outputHistory.Resize (ceil (tapLengthInSamples + output.size()));
    }
    ResetHistory();
}
void AllPass::ResetHistory()
{
    writeLocation = 0;
    outputHistory.Reset();
}
std::vector<Source *> AllPass::children()
{
    return children_;
}

} // namespace lst
