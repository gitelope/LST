
#ifndef LST_FileWrite_hpp
#define LST_FileWrite_hpp

#include <LST/Buffer.hpp>
#include <wav-plus-plus/Exceptions.hpp>
#include <cstdint>
#include <string>

namespace lst
{

enum class FileFormat
{
    WAV
    // AIFF - currently unsupported
    // BW64 - currently unsupported
};

enum class FileEncoding
{
    // linear PCM
    LPCM_U8,
    LPCM_16,
    LPCM_24,
    LPCM_32,

    // floating-point PCM
    FloatPCM_32,
    FloatPCM_64
};

// may throw FileWriteError
void WriteWAV (Buffer const &, uint16_t channels, uint32_t sampleRate, FileEncoding, std::string const & outFile);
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
