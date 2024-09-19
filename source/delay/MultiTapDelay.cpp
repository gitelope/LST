
#include "MultiTapDelay.hpp"
#include <stdexcept>
#include <cmath>
#include <cassert>

namespace lst
{

MultiTapDelay::MultiTapDelay (Source & input, InterpolationStrategy interpolationStrategy)
:input (input)
,table (interpolationStrategy)
{
    assert (emptyBuffer.size() == 0);
    emptyBuffer.shrink_to_fit();
}

void MultiTapDelay::WriteInputToBuffer (Buffer const & newSamples, int samplesRequested)
{
    readZero = writeLocation;
    for (int i = 0; i < samplesRequested; ++i)
    {
        table.WriteSample (writeLocation++, newSamples[i]);
        if (writeLocation >= table.size()) writeLocation -= table.size();
    }
}
void MultiTapDelay::ReserveMaximumDelayInSeconds (double delayRequested)
{
    if (delayRequested > maximumDelayNeeded)
    {
        maximumDelayNeeded = delayRequested;
    }
}
void MultiTapDelay::Reset()
{
    writeLocation = 0;
    if(!tableEmpty)
    {
        table.Reset();
        tableEmpty=true;
    }
}
void MultiTapDelay::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    Reset();
    sampleRate = sampleRate_;
    table.Resize (requiredTableSize (sampleRate,framesPerBuffer));
}
int MultiTapDelay::requiredTableSize (double sampleRate_, int framesPerBuffer)
{
    assert (sampleRate_ > 0);
    assert (framesPerBuffer > 0);
    auto result = ceil (maximumDelayNeeded * sampleRate_ + framesPerBuffer);
    assert (result <= std::numeric_limits<int>::max() && result >= std::numeric_limits<int>::min());
    return static_cast<int> (result);
}
void MultiTapDelay::Render (long long /*currentTimeInSamples*/, int samplesRequested)
{
    WriteInputToBuffer (input.out(), samplesRequested);
    tableEmpty = false;
    // Note: writeLocation is one after the location of the last sample written
    // readZero is the location of the first sample that was just written snd
    // thus the sample of zero delay.
}
std::vector<Source *> MultiTapDelay::children()
{
    return {&input};
}
void MultiTapDelay::out (Source const & tapTime,
                         Buffer & output,
                         int samplesRequested)
{
    const auto blockSize = output.size();
    assert (samplesRequested <= blockSize);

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

void MultiTapDelay::out (double tapLengthInSamples,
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
Buffer const & MultiTapDelay::out() const
{
    return MultiTapDelay::emptyBuffer;
}

Buffer MultiTapDelay::emptyBuffer;

} // namespace lst
