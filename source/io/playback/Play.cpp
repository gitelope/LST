
#include <LST/io/playback/Play.hpp>
#include <LST/io/playback/AudioPlayer.hpp>

namespace lst
{

void Play (GraphManager & graphManager, double gain, double duration, int channels)
{
    AudioPlayer player {channels, graphManager.frameRate(), graphManager.framesPerBuffer()};
    player.Play (graphManager, gain, duration);
}

}
