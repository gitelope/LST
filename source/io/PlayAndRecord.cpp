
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
             FileEncoding encoding,
             std::string const & filename)
{
    const double frameRate {graphManager.frameRate()};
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
    WriteToDisk (render, channels, static_cast<int>(frameRate), encoding, filename);
}

} // namespace lst
