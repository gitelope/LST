
#ifndef LST_Record_hpp
#define LST_Record_hpp

#include <LST/GraphManager.hpp>
#include <LST/io/file/FileWrite.hpp>
#include <string>

namespace lst
{

/// A convenience function that uses WriteWAV

void Record (GraphManager &,
             double gain, bool normalize,
             double duration, int channels,
             int concurrentRenderProcesses,
             FileFormat,
             FileEncoding,
             std::string const & filename);

} // namespace lst

#endif

