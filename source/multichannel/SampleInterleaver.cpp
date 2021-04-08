
#include "SampleInterleaver.hpp"
#include <cassert>

namespace lst
{

SampleInterleaver::SampleInterleaver(double gain)
:gain(gain)
,framesPerBuffer(0)
{}

void SampleInterleaver::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    for(int i=0; i<channels(); ++i)
    {
        auto channelOutput = soundSources.at(i)->out();
        
        assert(buffer.size()>0);
        AddChannelToOutputBuffer(i,channelOutput);
    }
}

std::vector<double> SampleInterleaver::out() const
{
    return buffer;
}

void SampleInterleaver::AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer)
{
    size_t frame = 0;
    for(auto const & currentInput : inputBuffer)
    {
        buffer[ channels()*frame++ + channel ] = gain * currentInput;
    }
}

void SampleInterleaver::AddInput(Source & input)
{
    soundSources.push_back(&input);
    buffer.resize(channels()*framesPerBuffer);
}

long SampleInterleaver::channels() const
{ return soundSources.size(); }

void SampleInterleaver::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    this->framesPerBuffer = framesPerBuffer;
    buffer.resize(channels()*this->framesPerBuffer);
}

std::vector<Source *> SampleInterleaver::children()
{
    auto result = std::vector<Source *>(soundSources.size());
    for(size_t i=0; i<soundSources.size(); ++i)
    {
        result[i] = soundSources[i];
    }
    return result;
}

} // namespace lst
