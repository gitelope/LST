
#ifndef LST_Play_hpp
#define LST_Play_hpp

#include "../../GraphManager.hpp"

namespace lst
{

/// a convenience function that uses AudioPlayer
void Play (GraphManager &, double gain, double duration, int channels);

} // namespace lst

#endif

