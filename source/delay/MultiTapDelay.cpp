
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

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        table.WriteSample (writeLocation++, newSamples[i]);
        if(writeLocation >= static_cast<long>(table.size()))
        {
            writeLocation -= table.size();
        }
    }
}
void MultiTapDelay::ReserveMaximumDelayInSeconds (double delayRequested)
{
    if (delayRequested > maximumDelayNeeded)
    {
        maximumDelayNeeded = delayRequested;
    }
}
void MultiTapDelay::MovePlayHeadBackSamples (long samples)
{
    long temp = writeLocation;
    temp -= samples;
    while( temp < 0)
    {
        temp += table.size();
    }
    writeLocation=temp;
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
size_t MultiTapDelay::requiredTableSize(double sampleRate, size_t framesPerBuffer)
{
    assert (sampleRate > 0);
    assert (framesPerBuffer > 0);
    return ceil (maximumDelayNeeded * sampleRate + framesPerBuffer);
}
void MultiTapDelay::Render (long long /*currentTimeInSamples*/, size_t samplesRequested)
{
    WriteInputToBuffer (input.out(), samplesRequested);
    tableEmpty = false;
    //note:  writeLocation is now at the end of the new buffer, not the beginning
}
std::vector<Source *> MultiTapDelay::children()
{
    return {&input};
}
void MultiTapDelay::out (Source const & tapTime,
                         std::vector<double> & output,
                         size_t samplesRequested)
{
    assert (samplesRequested <= output.size());
    const std::vector<double> tapTimes = tapTime.out();

    //make sure and use the right readLocation (not a buffer too late)

    assert(tapTimes.size()==output.size());
    assert(sampleRate>0);

    const double framesPerBuffer = output.size();
    for(size_t i=0; i<samplesRequested; i++)
    {
        assert(tapTimes[i] >= 0);
        const double tapLengthInSamples = tapTimes[i]*sampleRate;

        assert(tapLengthInSamples < table.size());

        // long - double + size_t - size_t
        double readLocation = writeLocation - tapLengthInSamples + i - framesPerBuffer;

        if(readLocation < 0)
        {
            readLocation += table.size();
            assert(readLocation >= 0);
        }
        if(readLocation >= table.size())
        {
            readLocation -= table.size();
            assert(readLocation < table.size());
        }
        assert(readLocation >= 0);
        assert(readLocation < table.size());

        output[i] = table.amplitudeViaSample (readLocation);
    }
}

void MultiTapDelay::out (double tapLengthInSamples,
                         std::vector<double> & output,
                         size_t samplesRequested)
{
    assert (samplesRequested <= output.size());

    //make sure and use the right readLocation (not a buffer too late)
    // long - double - size_t
    double readLocation = writeLocation-tapLengthInSamples-output.size();

    if(readLocation < 0)
    {
        readLocation += table.size();
        assert(readLocation >= 0 && readLocation < table.size());
    }
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        output [i] = table.amplitudeViaSample (readLocation++);

        //eachElement = table.amplitudeViaSample(readLocation);
        //readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in [0,1) where n is it's length
        if (readLocation>=table.size()) readLocation -= table.size();
    }
}

// warning: do not use this function or at least realize it returns an empty vector. exists to satisfy Source. use the other "out" methods which take either a constant tap time or time-varying tap time signal. 
std::vector<double> MultiTapDelay::out() const
{
    return {};
}

} // namespace lst
