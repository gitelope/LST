// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_FileWrite_hpp
#define LST_FileWrite_hpp

#include <LST/Buffer.hpp>
#include <cstdint>
#include <filesystem>
#include <stdexcept>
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
void WriteWAV (Buffer const &, std::uint16_t channels, std::uint32_t sampleRate, FileEncoding, std::filesystem::path const & outFile);
void Normalize (Buffer &);

enum class FileWriteErrorCode
{
    FileOpenFailure,
    IOFailure,
    InvalidArgument,
    WouldExceedSizeLimit, // e.g. WAV's size limit, imposed (mainly) by the use of 32-bit chunk sizes
    InternalError
};

class FileWriteError : public std::runtime_error
{
public:
    FileWriteError (std::string const & description, FileWriteErrorCode code)
    :std::runtime_error (description)
    ,code_ (code)
    {}

    FileWriteErrorCode code() const
    {
        return code_;
    }
private:
    FileWriteErrorCode code_;
};

} // namespace lst

#endif
