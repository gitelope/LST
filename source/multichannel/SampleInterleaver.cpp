
#include "SampleInterleaver.hpp"
#include <cassert>

namespace lst
{

SampleInterleaver::SampleInterleaver (double gain)
:gain (gain)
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
}

long SampleInterleaver::channels() const
{ return soundSources.size(); }

void SampleInterleaver::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize (channels() * framesPerBuffer);
}

std::vector<Source *> SampleInterleaver::children()
{
    return soundSources;
}

} // namespace lst
