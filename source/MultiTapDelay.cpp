
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

using std::cout;
using std::endl;

MultiTapDelay::MultiTapDelay(Source & input, InterpolationStrategy interpolationStrategy)
:maximumDelayNeeded(0)
,writeLocation(0)
,tableEmpty(true)
,source(&input)
,table(interpolationStrategy)
,sampleRate(0)
{}

void MultiTapDelay::SetInput(Source & input)
{
    source = &input;
}

void MultiTapDelay::WriteInputToBuffer(std::vector<double> const & newSamples)
{

    for(auto const & eachSample : newSamples)
    {
        table.WriteSample( writeLocation++, eachSample );
        if(writeLocation >= static_cast<long>(table.size()))
        {
            writeLocation -= table.size();
        }
    }
}
void MultiTapDelay::ReserveMaximumDelayInSeconds(double delayRequested)
{
    if(delayRequested>maximumDelayNeeded)
    {
        maximumDelayNeeded=delayRequested;
    }
}
void MultiTapDelay::MovePlayHeadBackSamples(long samples)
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
void MultiTapDelay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    Reset();
    this->sampleRate=sampleRate;
    table.Resize(requiredTableSize(sampleRate,framesPerBuffer));
}
size_t MultiTapDelay::requiredTableSize(double sampleRate, size_t framesPerBuffer)
{
    if (sampleRate<=0) throw std::invalid_argument("sample rate must be positive.");
    if (framesPerBuffer==0) throw std::invalid_argument("buffer size must be a positive integer.");
    return ceil(maximumDelayNeeded*sampleRate+framesPerBuffer);
}
void MultiTapDelay::Render(long long currentTimeInSamples)
{
    assert(source!=nullptr);  // shouldn't be possible
    WriteInputToBuffer( source->out() );
    tableEmpty=false;
    //note:  writeLocation is now at the end of the new buffer, not the beginning
}
std::vector<Source *> MultiTapDelay::children()
{
    return {source};
}
void MultiTapDelay::out(Source const & tapTime, std::vector<double> & output)
{
    const std::vector<double> tapTimes = tapTime.out();

    //make sure and use the right readLocation (not a buffer too late)

    assert(tapTimes.size()==output.size());
    assert(sampleRate>0);

    const double framesPerBuffer = output.size();
    for(size_t i=0; i<tapTimes.size(); i++)
    {
        assert(tapTimes.at(i) >= 0);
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

        output[i] = table.amplitudeViaSample(readLocation);
    }
}

void MultiTapDelay::out(double tapLengthInSamples, std::vector<double> & output)
{
    // any useful assertions to add here?

    //make sure and use the right readLocation (not a buffer too late)
    // long - double - size_t
    double readLocation = writeLocation-tapLengthInSamples-output.size();

    if(readLocation < 0)
    {
        readLocation += table.size();
        assert(readLocation >= 0 && readLocation < table.size());
    }
    
    for(auto & eachElement : output)
    {
        eachElement = table.amplitudeViaSample(readLocation++);

        //eachElement = table.amplitudeViaSample(readLocation);
        //readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in [0,1) where n is it's length
        if(readLocation>=table.size()) readLocation -= table.size();
    }
}

// warning: do not use this function or at least realize it returns an empty vector. exists to satisfy Source. use the other "out" methods which take either a constant tap time or time-varying tap time signal. 
std::vector<double> MultiTapDelay::out() const
{
    return {};
}