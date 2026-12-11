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

    const int tableSize {table.size()};

    for (int i=0; i<samplesRequested; i++)
    {
        assert (tapTimes[i] >= 0);
        const double tapLengthInSamples = tapTimes[i] * sampleRate;
        assert (tapLengthInSamples < tableSize);

        // Wrap the whole-sample position before subtracting the delay, which
        // may be fractional. The integer arithmetic is exact, so the read
        // position is rounded once and comes out the same regardless of the
        // sequence of block sizes rendered.
        // (Better for testing, and results are at least as good as only
        // wrapping readLocation.)
        int zeroDelayLocation = readZero + i;
        if (zeroDelayLocation >= tableSize) zeroDelayLocation -= tableSize;

        // Compute read location from already-wrapped zeroDelayLocation:
        double readLocation = zeroDelayLocation - tapLengthInSamples;
        if (readLocation < 0) readLocation += tableSize;
        // Rarely needed: only when the wrap above adds tableSize to a tiny
        // negative number, which can round up to exactly tableSize.
        if (readLocation >= tableSize) readLocation -= tableSize;
        // readLocation can fall between the last sample and the end of the
        // table: LookupTable wraps around and interpolates with sample 0.
        assert (readLocation >= 0 && readLocation < tableSize);

        output[i] = table.amplitudeViaSample (readLocation);
    }
}

void RingBuffer::out (double tapLengthInSamples,
                      Buffer & output,
                      int samplesRequested)
{
    assert (samplesRequested <= output.size());

    const int tableSize {table.size()};
    assert (tapLengthInSamples >= 0 && tapLengthInSamples < tableSize);

    for (int i = 0; i < samplesRequested; ++i)
    {
        // Wrap the whole-sample position before subtracting the delay, as in
        // the out() above, so the read position comes out the same regardless
        // of the sequence of block sizes rendered.
        int zeroDelayLocation = readZero + i;
        if (zeroDelayLocation >= tableSize) zeroDelayLocation -= tableSize;

        double readLocation = zeroDelayLocation - tapLengthInSamples;
        if (readLocation < 0) readLocation += tableSize;
        // Rarely needed: see the out() above.
        if (readLocation >= tableSize) readLocation -= tableSize;
        // readLocation can fall between the last sample and the end of the
        // table: LookupTable wraps around and interpolates with sample 0.
        assert (readLocation >= 0 && readLocation < tableSize);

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
