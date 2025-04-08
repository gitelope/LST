
#ifndef LST_PlayAndRecord_hpp
#define LST_PlayAndRecord_hpp

#include <string>
#include "../GraphManager.hpp"

namespace lst
{

void Play (GraphManager &, double gain, double duration, int channels, double sampleRate, int framesPerBuffer);
void Record (GraphManager &, double gain, bool normalize, double duration, int channels, double sampleRate, int framesPerBuffer, int concurrentRenderProcesses, std::string const & filename);

} // namespace lst

#endif
