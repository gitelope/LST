
#ifndef LST_Record_hpp
#define LST_Record_hpp

#include <LST/GraphManager.hpp>
#include <LST/io/file/FileWrite.hpp>
#include <filesystem>

namespace lst
{

/// A convenience function that uses WriteWAV

void Record (GraphManager &,
             double gain, bool normalize,
             double duration, int channels,
             int concurrentRenderProcesses,
             FileFormat,
             FileEncoding,
             std::filesystem::path const & filepath);

} // namespace lst

#endif

