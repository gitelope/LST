
#include "PlayAndRecord.hpp"
#include "AudioPlayer.hpp"
#include <algorithm>
#include <cmath>

namespace lst
{

void Play (GraphManager & graphManager, double gain, double duration, int channels)
{
    AudioPlayer player {channels, graphManager.frameRate(), graphManager.framesPerBuffer()};
    player.Play (graphManager, gain, duration);
}

void Record (GraphManager & graphManager,
             double gain, bool normalize,
             double duration, int channels,
             int concurrentRenderProcesses,
             FileFormat format,
             FileEncoding encoding,
             std::string const & filename)
{
    const auto frameRate {graphManager.frameRate()};
    const int framesPerBuffer {graphManager.framesPerBuffer()};

    const auto lengthInFrames {static_cast<int> (std::round (duration * frameRate))};

    Buffer render (lengthInFrames * channels);

    int remainingFramesToRender {lengthInFrames};

    while (remainingFramesToRender)
    {
        const int framesToRender {std::min (framesPerBuffer, remainingFramesToRender)};
        const int start {lengthInFrames - remainingFramesToRender};

        Buffer const & out = graphManager.out (concurrentRenderProcesses, framesToRender);
        for (int frame = start; frame < start + framesToRender; ++frame)
        {
            for (int channel = 0; channel < channels; ++channel)
            {
                render [frame * channels + channel] = gain * out [(frame - start) * channels + channel];
            }
        }
        remainingFramesToRender -= framesToRender;
    }
    if (normalize) Normalize (render);
    switch (format)
    {
        case FileFormat::WAV: WriteWAV (render, static_cast<uint16_t> (channels), static_cast<uint32_t> (frameRate), encoding, filename);
            break;
        default: throw FileWriteError ("Oops, support has not been added for this FileFormat inside lst::Record().");
    }


}

} // namespace lst
