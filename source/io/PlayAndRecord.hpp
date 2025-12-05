
#ifndef LST_PlayAndRecord_hpp
#define LST_PlayAndRecord_hpp

#include <string>
#include "../GraphManager.hpp"
#include "FileWrite.hpp"

namespace lst
{

void Play (GraphManager &, double gain, double duration, int channels);

void Record (GraphManager &,
             double gain, bool normalize,
             double duration, int channels,
             int concurrentRenderProcesses,
             FileFormat,
             FileEncoding,
             std::string const & filename);

} // namespace lst

#endif
