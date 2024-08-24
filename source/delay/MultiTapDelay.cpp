
#include "MultiTapDelay.hpp"
#include <stdexcept>
#include <cmath>
#include <cassert>

namespace lst
{

MultiTapDelay::MultiTapDelay (Source & input, InterpolationStrategy interpolationStrategy)
:input (input)
,table (interpolationStrategy)
{}

void MultiTapDelay::WriteInputToBuffer (std::vector<double> const & newSamples, size_t samplesRequested)
{
    readZero = writeLocation;
    for (size_t i = 0; i < samplesRequested; ++i)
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
void MultiTapDelay::PrepareToPlay (double sampleRate_, std::size_t framesPerBuffer)
{
    Reset();
    sampleRate = sampleRate_;
    table.Resize (requiredTableSize (sampleRate,framesPerBuffer));
}
size_t MultiTapDelay::requiredTableSize (double sampleRate_, size_t framesPerBuffer)
{
    assert (sampleRate_ > 0);
    assert (framesPerBuffer > 0);
    return static_cast<size_t> (ceil (maximumDelayNeeded * sampleRate_ + framesPerBuffer));
}
void MultiTapDelay::Render (long long /*currentTimeInSamples*/, size_t samplesRequested)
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
                         std::vector<double> & output,
                         size_t samplesRequested)
{
    const auto blockSize = output.size();
    assert (samplesRequested <= blockSize);

    const auto tapTimes = tapTime.out();

    assert (tapTimes.size() == output.size());
    assert (sampleRate>0);

    for (size_t i=0; i<samplesRequested; i++)
    {
        assert (tapTimes[i] >= 0);
        const double tapLengthInSamples = tapTimes[i] * sampleRate;
        assert (tapLengthInSamples < table.size());

        // size_t + size_t - double
        double readLocation = readZero + i - tapLengthInSamples;
        if (readLocation < 0) readLocation += table.size();
        if (readLocation >= table.size()) readLocation -= table.size();
        assert (readLocation >= 0 && readLocation < table.size());

        output[i] = table.amplitudeViaSample (readLocation);
    }
}

void MultiTapDelay::out (double tapLengthInSamples,
                         std::vector<double> & output,
                         size_t samplesRequested)
{
    assert (samplesRequested <= output.size());

    // size_t - double
    double start = readZero - tapLengthInSamples;
    if (start < 0) start += table.size();
    assert (start >= 0 && start < table.size());

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        auto readLocation = start + i;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in [0,1) where n is it's length
        if (readLocation >= table.size()) readLocation -= table.size();
        output [i] = table.amplitudeViaSample (readLocation);
    }
}

// warning: do not use this function or at least realize it returns an empty vector. exists to satisfy Source. use the other "out" methods which take either a constant tap time or time-varying tap time signal. 
std::vector<double> MultiTapDelay::out() const
{
    return {};
}

} // namespace lst
