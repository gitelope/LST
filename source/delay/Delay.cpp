
#include "Delay.hpp"
#include <cassert>

namespace lst
{

Delay::Delay(double delayTime, Source & inputSignal, InterpolationStrategy is)
:delayTime(delayTime)
,sampleRate(0)
,writeLocation(0)
,table(is)
,inputSignal(&inputSignal)
{}

void Delay::SetInput(Source & inputSignal)
{ this->inputSignal = &inputSignal; }

void Delay::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    //read in from Source
    //store in table
    WriteSamples( inputSignal->out() );
    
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
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
    //prevent overlap of read and write
    //make sure delay line is big enough (assuming linear interpolation)
    table.Resize(ceil(delayTime*sampleRate+buffer.size()));
    ResetHistory();
}
std::vector<Source *> Delay::children()
{
    return {inputSignal};
}
void Delay::ResetHistory()
{
    writeLocation=0;
    table.Reset();
}

} // namespace lst
