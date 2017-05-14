
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

using std::cout;
using std::endl;

MultiTapDelay::MultiTapDelay()
:
tableLengthInSeconds(0),
sampleRate(0),
writeLocation(0),
tableEmpty(true),
framesPerBuffer(0)
{}

void MultiTapDelay::RegisterSource(SharedSource & soundSource)
{
    assert(soundSource!=nullptr);
    mSource = soundSource;
    //currentTimeInSamples = -1;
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
void MultiTapDelay::ReportDelayTapInSeconds(double seconds)
{
    //assert(sampleRate!=0);
    //makes table larger if necessary to accomodate the reported tap length
    if(seconds>tableLengthInSeconds)
    {
        tableLengthInSeconds=seconds;
        const std::size_t length = ceil(tableLengthInSeconds*sampleRate);
        if(length > table.size()) table.Resize(length);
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
    this->framesPerBuffer = framesPerBuffer;
    AdjustTableSize(sampleRate);
}
void MultiTapDelay::AdjustTableSize(double newSampleRate)
{
    assert(tableLengthInSeconds!=0);
    if(newSampleRate != sampleRate)
    {
        sampleRate = newSampleRate;
        const std::size_t length = ceil(tableLengthInSeconds*sampleRate);
        table.Resize(length);
    }
}
void MultiTapDelay::Render(long long currentTimeInSamples)
{
    assert(mSource!=nullptr);
    WriteInputToBuffer( mSource->out() );
    tableEmpty=false;
    //note:  writeLocation is now at the end of the new buffer, not the beginning
}
std::vector<Source *> MultiTapDelay::children()
{
    return {mSource.get()};
}
void MultiTapDelay::out(SharedSource const & tapTime, std::vector<double> & output)
{
    assert(tapTime!=nullptr);

    const std::vector<double> tapTimes = tapTime->out();
    
    //make sure and use the right readLocation (not a buffer too late)
    
    assert(tapTimes.size()==framesPerBuffer);
    assert(output.size()==framesPerBuffer);
    assert(sampleRate>0);
    
    for(size_t i=0; i<framesPerBuffer; i++)
    {
        assert(tapTimes.at(i) >= 0);
        const double tapLengthInSamples = tapTimes.at(i)*sampleRate;

        assert(tapLengthInSamples < table.size());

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
    double readLocation = writeLocation-framesPerBuffer-tapLengthInSamples;

    if(readLocation < 0)
    {
        readLocation += table.size();
        assert(readLocation > 0);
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