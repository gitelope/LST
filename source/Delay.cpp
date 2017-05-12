
#include "Delay.h"
#include <iostream>
#include <cassert>

Delay::Delay(double delayTime)
:
delayTime(delayTime),
sampleRate(0),
writeLocation(0)
{}

Delay::Delay(double delayTime, SharedSource & inputSignal)
:
delayTime(delayTime),
sampleRate(0),
writeLocation(0),
soundSource(inputSignal)
{
    assert(inputSignal!=nullptr);
}

void Delay::Render(long long time)
{
    //read in from Source
    //store in table
    assert( soundSource != nullptr );
    WriteSamples( soundSource->out() );
    
    const double tapLengthInSamples = delayTime * sampleRate;
    
    //does this assertion make sense in this context. came from MTD::out()
    //assert(tapLengthInSamples <= table.size());
    
    double readLocation = writeLocation - tapLengthInSamples  - buffer.size();
    
    if(readLocation < 0) readLocation += table.size();
    
    assert(readLocation >= 0);
    assert(readLocation < table.size());
    
    //read samples from table
    //write samples to buffer
    for(auto & eachSample : buffer)
    {
        eachSample = table.amplitudeViaSample(readLocation);
        readLocation++;
        if(readLocation >= table.size())
        {
            readLocation -= table.size();
        }
    }
}
std::vector<double> Delay::out() const
{
    return buffer;
}

void Delay::SetDelayTime(double delayTime)
{
    this->delayTime=delayTime;
}
void Delay::SetInput(SharedSource & input)
{
    assert(input != nullptr);
    soundSource = input;
}

void Delay::WriteSamples(std::vector<double> const & newSamples)
{
    for(auto const & eachSample : newSamples)
    {
        table.WriteSample(writeLocation,eachSample);
        writeLocation++;
        if(writeLocation >= table.size()) writeLocation -= table.size();
    }
}
void Delay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    //prevent overlap of read and write
    //imposes minimum size on delay based on block size
    assert(delayTime*sampleRate<=table.size());
    //make sure delay line is big enough (assuming linear interpolation)
    table.Resize(ceil(delayTime*sampleRate+buffer.size()));
    ResetHistory();
}
std::vector<Source *> Delay::children()
{
    return {soundSource.get()};
}
void Delay::ResetHistory()
{
    writeLocation=0;
    table.Reset();
}
void Delay::SetSampleRate(double newSampleRate)
{
    if(newSampleRate!=sampleRate)
    {
        assert(newSampleRate!=0);
        sampleRate=newSampleRate;
        const long newDelayLineLengthInSamples = ceil(delayTime*sampleRate);
        table.Resize(newDelayLineLengthInSamples);
    }
}
