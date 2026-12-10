// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/Delay.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

Delay::Delay (double delayTime_, Source & input_, InterpolationStrategy is)
:delayTime (delayTime_)
,table (is)
,input (&input_)
{}

void Delay::SetInput (Source & newInput)
{
    input = &newInput;
    children_ = {input};
}

void Delay::Render (long long /*time*/, int samplesRequested)
{
    // Read in from Source.
    // Store in table.
    WriteSamples (input->out(), samplesRequested);

    double readLocation = writeLocation - delayInSamples - samplesRequested;

    if (readLocation < 0) readLocation += table.size();

    assert (readLocation >= 0);
    assert (readLocation < table.size());

    // read samples from table
    // write samples to buffer
    for (int i = 0; i < samplesRequested; ++i)
    {
        output[i] = table.amplitudeViaSample (readLocation++);
        if (readLocation >= table.size()) readLocation -= table.size();
    }
}
Buffer const & Delay::out() const
{
    return output;
}

void Delay::WriteSamples (Buffer const & input_, int samplesRequested)
{
    assert (samplesRequested <= input_.size());
    for (int i = 0; i < samplesRequested; ++i)
    {
        table [writeLocation] = input_[i];
        writeLocation++;
        if (writeLocation >= table.size()) writeLocation -= table.size();
    }
}
void Delay::PrepareToPlay (double sampleRate, int framesPerBuffer)
{
    delayInSamples = delayTime * sampleRate;
    output.resize (framesPerBuffer);
    // prevent overlap of read and write
    // make sure delay line is big enough (assuming linear interpolation)
    table.Resize (static_cast<int> (std::ceil (delayInSamples + output.size())));
    ResetHistory();
}
std::vector<Source *> const & Delay::children()
{
    return children_;
}
void Delay::ResetHistory()
{
    writeLocation = 0;
    table.Reset();
}

} // namespace lst
