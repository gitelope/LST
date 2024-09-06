
#include "SampleInterleaver.hpp"
#include <cassert>

namespace lst
{

SampleInterleaver::SampleInterleaver (double gain)
:gain (gain)
{}

void SampleInterleaver::Render (long long /*time*/, int samplesRequested)
{
    for (int i = 0; i < channels(); ++i)
    {
        Buffer const & channelOutput = soundSources[static_cast<size_t>(i)]->out();
        AddChannelToOutputBuffer (i, channelOutput, samplesRequested);
    }
}

Buffer const & SampleInterleaver::out() const
{
    return buffer;
}

void SampleInterleaver::AddChannelToOutputBuffer (int channel,
                                                  Buffer const & inputBuffer,
                                                  int samplesRequested)
{
    assert (samplesRequested <= inputBuffer.size());
    const auto numChannels = channels();
    for (int i = 0; i < samplesRequested; ++i)
    {
        int j = numChannels * i + channel;
        buffer[j] = gain * inputBuffer[i];
    }
}

void SampleInterleaver::AddInput (Source & input)
{
    soundSources.push_back (&input);
}

int SampleInterleaver::channels() const
{
    return static_cast<int> (soundSources.size());
}

void SampleInterleaver::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (channels() * framesPerBuffer);
}

std::vector<Source *> SampleInterleaver::children()
{
    return soundSources;
}

} // namespace lst
