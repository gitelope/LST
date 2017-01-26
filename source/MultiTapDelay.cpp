
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

using std::cout;
using std::endl;

void MultiTapDelay::ResetVisitedStatus(){}

MultiTapDelay::MultiTapDelay()
:
tableLengthInSeconds(0),
sampleRate(0),
writeLocation(0),
mSizeOfLastBufferReadIn(0),
currentTimeInSamples(-1),
prepared(false),
tableEmpty(true),
framesPerBuffer(0)
{}

void MultiTapDelay::RegisterSource(SharedSource & soundSource)
{
    assert(soundSource!=nullptr);
    mSource = soundSource;
    currentTimeInSamples = -1;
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
    currentTimeInSamples = -1;
}
void MultiTapDelay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != this->framesPerBuffer)
    {
        prepared = true;
        Reset();
        this->framesPerBuffer = framesPerBuffer;
        AdjustTableSize(sampleRate);
        if(mSource!=nullptr)
        {
            mSource->PrepareToPlay(sampleRate, framesPerBuffer);
        }
    }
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
void MultiTapDelay::out(SharedSource const & tapTime, double sampleRate, std::vector<double> & buffer, long long time)
{
    assert(mSource!=nullptr);
    assert(tapTime!=nullptr);

    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        WriteInputToBuffer( mSource->out( time ) );
        tableEmpty=false;
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
    }

    const std::vector<double> tapTimes = tapTime->out( time );
    
    //make sure and use the right readLocation (not a buffer too late)
    
    assert(tapTimes.size()==buffer.size());
    
    for(size_t i=0; i<buffer.size(); i++)
    {
        assert(tapTimes.at(i) >= 0);
        const double tapLengthInSamples = tapTimes.at(i)*sampleRate;

        assert(tapLengthInSamples < table.size());

        double readLocation = writeLocation - tapLengthInSamples + i +  - mSizeOfLastBufferReadIn;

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

        buffer.at(i) = table.amplitudeViaSample(readLocation);
    }
}

void MultiTapDelay::out(double tapLengthInSamples, std::vector<double> & buffer, long long time)
{
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        WriteInputToBuffer(mSource->out(time));
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
    }

    //make sure and use the right readLocation (not a buffer too late)
    double readLocation = writeLocation-mSizeOfLastBufferReadIn-tapLengthInSamples;

    if(readLocation < 0)
    {
        readLocation += table.size();
        assert(readLocation > 0);
    }
    
    for(auto & eachElement : buffer)
    {
        eachElement = table.amplitudeViaSample(readLocation++);

        //eachElement = table.amplitudeViaSample(readLocation);
        //readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in [0,1) where n is it's length
        if(readLocation>=table.size()) readLocation -= table.size();
    }
}
