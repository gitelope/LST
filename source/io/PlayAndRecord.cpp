
#include "PlayAndRecord.hpp"
#include "AudioPlayer.hpp"
#include "FileWrite.hpp"

namespace lst
{

void Play (GraphManager & graphManager, double gain, double duration, int channels)
{
    AudioPlayer player {channels, graphManager.frameRate(), graphManager.framesPerBuffer()};
    player.Play (graphManager, gain, duration);
}

void Record (GraphManager & graphManager, double gain, bool normalize, double duration, int channels,
             int concurrentRenderProcesses, std::string const & filename)
{
    double const & frameRate {graphManager.frameRate()};
    int const & framesPerBuffer {graphManager.framesPerBuffer()};

    const int lengthInFrames {static_cast<int> (duration * frameRate)};

    Buffer rendered (lengthInFrames * channels);

    int remainingFramesToRender {lengthInFrames};

    while (remainingFramesToRender)
    {
        const int framesToRender = std::min (framesPerBuffer, remainingFramesToRender);
        const int start {lengthInFrames - remainingFramesToRender};

        Buffer const & out = graphManager.out (concurrentRenderProcesses, framesToRender);
        for (int frame = start; frame < start + framesToRender; ++frame)
        {
            for (int channel = 0; channel < channels; ++channel)
            {
                rendered [frame * channels + channel] = gain * out [(frame - start) * channels + channel];
            }
        }
        remainingFramesToRender -= framesToRender;
    }
    if (normalize) Normalize (rendered);
    WriteToDisk (rendered, channels, static_cast<int>(frameRate), filename);
}

} // namespace lst
