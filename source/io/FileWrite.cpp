
#include "FileWrite.hpp"
#include "../../WAV-plus-plus/shared/Writer.hpp"
#include <cmath>

namespace lst
{

wav::ExportFormat converted (FileEncoding);

void WriteToDisk (Buffer const & buffer, int channels, int sampleRate, FileEncoding encoding, std::string const & outFile)
{
    try
    {
        wav::Writer writer {outFile, converted (encoding), static_cast<uint32_t>(sampleRate), static_cast<uint16_t>(channels)};
        writer.write (buffer.data(), static_cast<size_t>(buffer.size()));
    }
    catch (wav::WriteError const & e)
    {
        throw FileWriteError (e.what());
    }
}

void Normalize (Buffer & buffer)
{
    double max {0};
    for (auto sample : buffer)
    {
        max = std::max (max, std::abs(sample));
    }
    if (max != 0)
    {
        for (auto & sample : buffer) sample /= max;
    }
}

wav::ExportFormat converted (FileEncoding encoding)
{
    switch (encoding)
    {
        case FileEncoding::WAV_LPCM_8:       return wav::ExportFormat::LinearPCM_8;
        case FileEncoding::WAV_LPCM_16:      return wav::ExportFormat::LinearPCM_16;
        case FileEncoding::WAV_LPCM_24:      return wav::ExportFormat::LinearPCM_24;
        case FileEncoding::WAV_LPCM_32:      return wav::ExportFormat::LinearPCM_32;

        case FileEncoding::WAV_FloatPCM_32:  return wav::ExportFormat::FloatPCM_32;
        case FileEncoding::WAV_FloatPCM_64:  return wav::ExportFormat::FloatPCM_64;
    }

}

} // namespace lst
