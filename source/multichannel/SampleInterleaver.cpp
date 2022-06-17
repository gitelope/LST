
#include "SampleInterleaver.hpp"
#include <cassert>

namespace lst
{

SampleInterleaver::SampleInterleaver (double gain)
:gain (gain)
,framesPerBuffer (0)
{}

void SampleInterleaver::Render (long long /*time*/, size_t samplesRequested)
{
    for (int i = 0; i <channels(); ++i)
    {
        const auto channelOutput = soundSources[i]->out();
        AddChannelToOutputBuffer (i, channelOutput, samplesRequested);
    }
}

std::vector<double> SampleInterleaver::out() const
{
    return buffer;
}

void SampleInterleaver::AddChannelToOutputBuffer (int channel,
                                                  std::vector<double> const & inputBuffer,
                                                  size_t samplesRequested)
{
    assert (samplesRequested <= inputBuffer.size());
    const auto numChannels = channels();
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer [numChannels * i + channel] = gain * inputBuffer[i];
    }
}

void SampleInterleaver::AddInput (Source & input)
{
    soundSources.push_back (&input);
    buffer.resize (channels() * framesPerBuffer);
}

long SampleInterleaver::channels() const
{ return soundSources.size(); }

void SampleInterleaver::PrepareToPlay (double sampleRate_, std::size_t framesPerBuffer_)
{
    sampleRate = sampleRate_;
    framesPerBuffer = framesPerBuffer_;
    buffer.assign (channels() * framesPerBuffer, 0);
}

std::vector<Source *> SampleInterleaver::children()
{
    return soundSources;
}

} // namespace lst
