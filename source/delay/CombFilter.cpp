
#include "CombFilter.hpp"
#include <cassert>

namespace lst
{

CombFilter::CombFilter (double delayTime, double feedback, Source & inputSignal, InterpolationStrategy is)
:delayTime (delayTime)
,feedbackGain (feedback)
,inputSignal (inputSignal)
,outputHistory (is)
{}

void CombFilter::Render (long long /*time*/, size_t samplesRequested)
{
    // y[n] = x[n] + g * y[n-d]

    assert (samplesRequested <= output.size());

    // read in buffer of input
    const auto input = inputSignal.out();
    assert (input.size() == output.size());
    for (size_t i=0; i < samplesRequested; ++i)
    {
        
        // read from table, multiply by gain, and add to input
        double readLocation = writeLocation - delayInSamples;
        if (readLocation < 0) readLocation += outputHistory.size();
        assert (readLocation >= 0);
        assert (readLocation < outputHistory.size());
        output[i] = input[i] + feedbackGain * outputHistory.amplitudeViaSample(readLocation);
        
        // write to table
        outputHistory.WriteSample(writeLocation++, output[i]);
        if (writeLocation >= outputHistory.size()) writeLocation -= outputHistory.size();
    }
}
std::vector<double> CombFilter::out() const
{
    return output;
}
void CombFilter::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    assert (sampleRate > 0);

    output.resize (framesPerBuffer);

    // minimum delay time is one sample
    assert (delayTime >= 1./sampleRate);
    delayInSamples = delayTime * sampleRate;

    // prevent overlap of read and write
    // make sure delay line is big enough (assuming linear interpolation)
    outputHistory.Resize (static_cast<size_t> (ceil (delayInSamples + output.size())));
    ResetHistory();
}
void CombFilter::ResetHistory()
{
    writeLocation = 0;
    outputHistory.Reset();
}
std::vector<Source *> CombFilter::children()
{
    return children_;
}

} // namespace lst
