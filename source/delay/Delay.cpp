
#include "Delay.hpp"
#include <cassert>

namespace lst
{

Delay::Delay (double delayTime, Source & input, InterpolationStrategy is)
:delayTime (delayTime)
,table (is)
,input (&input)
{}

void Delay::SetInput (Source & newInput)
{
    input = &newInput;
    children_ = {input};
}

void Delay::Render (long long /*time*/, size_t samplesRequested)
{
    // Read in from Source.
    // Store in table.
    WriteSamples (input->out(), samplesRequested);
    
    double readLocation = writeLocation - delayInSamples  - output.size();
    
    if (readLocation < 0) readLocation += table.size();
    
    assert (readLocation >= 0);
    assert (readLocation < table.size());
    
    // read samples from table
    // write samples to buffer
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        output[i] = table.amplitudeViaSample (readLocation++);
        if (readLocation >= table.size()) readLocation -= table.size();
    }
}
std::vector<double> Delay::out() const
{
    return output;
}

void Delay::WriteSamples (std::vector<double> const & input_, size_t samplesRequested)
{
    assert (samplesRequested <= input_.size());
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        table.WriteSample (writeLocation, input_[i]);
        writeLocation++;
        if (writeLocation >= table.size()) writeLocation -= table.size();
    }
}
void Delay::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    delayInSamples = delayTime * sampleRate;
    output.resize (framesPerBuffer);
    // prevent overlap of read and write
    // make sure delay line is big enough (assuming linear interpolation)
    table.Resize (static_cast<size_t> (ceil (delayInSamples + output.size())));
    ResetHistory();
}
std::vector<Source *> Delay::children()
{
    return children_;
}
void Delay::ResetHistory()
{
    writeLocation = 0;
    table.Reset();
}

} // namespace lst
