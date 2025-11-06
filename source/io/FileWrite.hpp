
#ifndef LST_FileWrite_hpp
#define LST_FileWrite_hpp

#include <string>
#include "../Buffer.hpp"
#include "../../WAV-plus-plus/shared/Exceptions.hpp"

namespace lst
{

enum class FileEncoding
{
    // linear PCM
    WAV_LPCM_8,
    WAV_LPCM_16,
    WAV_LPCM_24,
    WAV_LPCM_32,

    // floating-point PCM
    WAV_FloatPCM_32,
    WAV_FloatPCM_64
};

// may throw FileWriteError
void WriteToDisk (Buffer const &, int channels, int sampleRate, FileEncoding, std::string const & outFile);
void Normalize (Buffer &);

class FileWriteError : public wav::WriteError
{
public:
    FileWriteError (std::string const & description)
    :wav::WriteError (description)
    {}
};

} // namespace lst

#endif
