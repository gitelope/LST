// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/RingBuffer.hpp>
#include <stdexcept>
#include <cmath>
#include <cassert>
#include <limits>

namespace lst
{

RingBuffer::RingBuffer (Source & input_, InterpolationStrategy interpolationStrategy)
:input (input_)
,table (interpolationStrategy)
{
    assert (emptyBuffer.size() == 0);
    emptyBuffer.shrink_to_fit();
}

void RingBuffer::WriteInputToLookupTable (Buffer const & newSamples, int samplesRequested)
{
    readZero = writeLocation;
    for (int i = 0; i < samplesRequested; ++i)
    {
        table [writeLocation++] = newSamples[i];
        if (writeLocation >= table.size()) writeLocation -= table.size();
    }
}
void RingBuffer::ReserveMaximumDelayInSeconds (double delayRequested)
{
    if (delayRequested > maximumDelayNeeded)
    {
        maximumDelayNeeded = delayRequested;
    }
}
void RingBuffer::Reset()
{
    writeLocation = 0;
    if(!tableEmpty)
    {
        table.Reset();
        tableEmpty=true;
    }
}
void RingBuffer::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    Reset();
    sampleRate = sampleRate_;
    table.Resize (requiredTableSize (framesPerBuffer));
}
int RingBuffer::requiredTableSize (int framesPerBuffer)
{
    assert (sampleRate > 0);
    assert (framesPerBuffer > 0);
    auto result = std::ceil (maximumDelayNeeded * sampleRate + framesPerBuffer);
    assert (result <= std::numeric_limits<int>::max() && result >= std::numeric_limits<int>::min());
    return static_cast<int> (result);
}
void RingBuffer::Render (long long /*currentTimeInSamples*/, int samplesRequested)
{
    WriteInputToLookupTable (input.out(), samplesRequested);
    tableEmpty = false;
    // Note: writeLocation is one after the location of the last sample written
    // readZero is the location of the first sample that was just written snd
    // thus the sample of zero delay.
}
std::vector<Source *> const & RingBuffer::children()
{
    return children_;
}
void RingBuffer::out (Source const & tapTime,
                      Buffer & output,
                      int samplesRequested)
{
    assert (samplesRequested <= output.size());

    Buffer const & tapTimes = tapTime.out();

    assert (tapTimes.size() == output.size());
    assert (sampleRate>0);

    for (int i=0; i<samplesRequested; i++)
    {
        assert (tapTimes[i] >= 0);
        const double tapLengthInSamples = tapTimes[i] * sampleRate;
        assert (tapLengthInSamples < table.size());

        double readLocation = readZero + i - tapLengthInSamples;
        if (readLocation < 0) readLocation += table.size();
        if (readLocation >= table.size()) readLocation -= table.size();
        assert (readLocation >= 0 && readLocation < table.size());

        output[i] = table.amplitudeViaSample (readLocation);
    }
}

void RingBuffer::out (double tapLengthInSamples,
                      Buffer & output,
                      int samplesRequested)
{
    assert (samplesRequested <= output.size());

    double start = readZero - tapLengthInSamples;
    if (start < 0) start += table.size();
    assert (start >= 0 && start < table.size());

    for (int i = 0; i < samplesRequested; ++i)
    {
        auto readLocation = start + i;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in [0,1) where n is it's length
        if (readLocation >= table.size()) readLocation -= table.size();
        output [i] = table.amplitudeViaSample (readLocation);
    }
}

// warning: do not use this function or at least realize it returns an empty buffer. exists to satisfy Source. use the other "out" methods which take either a constant tap time or time-varying tap time signal.
Buffer const & RingBuffer::out() const
{
    return RingBuffer::emptyBuffer;
}

Buffer RingBuffer::emptyBuffer;

} // namespace lst
