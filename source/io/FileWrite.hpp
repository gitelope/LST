

#ifndef LST_FileWrite_hpp
#define LST_FileWrite_hpp

#include <string>

#include "../Buffer.hpp"

namespace lst
{

// may throw FileWriteError
void WriteToDisk (Buffer const & buffer, int channels, int sampleRate, std::string const & outFile);
void Normalize (Buffer & buffer);

class FileWriteError : public std::runtime_error
{
public:
    FileWriteError (std::string const & description)
    : std::runtime_error (description)
    {}
};

} // namespace lst

#endif
