
#include "FileWrite.hpp"
#include "../../wav-plus-plus/shared/Writer.hpp"
#include <cmath>

namespace lst
{

wav::ExportFormat fileEncodingToWavPlusPlusExportFormat (FileEncoding);

void WriteWAV (Buffer const & buffer, uint16_t channels, uint32_t sampleRate, FileEncoding encoding, std::string const & outFile)
{
    try
    {
        wav::Writer writer {outFile, fileEncodingToWavPlusPlusExportFormat (encoding), sampleRate, channels};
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

wav::ExportFormat fileEncodingToWavPlusPlusExportFormat (FileEncoding encoding)
{
    switch (encoding)
    {
        case FileEncoding::LPCM_U8:     return wav::ExportFormat::LinearPCM_8;
        case FileEncoding::LPCM_16:     return wav::ExportFormat::LinearPCM_16;
        case FileEncoding::LPCM_24:     return wav::ExportFormat::LinearPCM_24;
        case FileEncoding::LPCM_32:     return wav::ExportFormat::LinearPCM_32;

        case FileEncoding::FloatPCM_32: return wav::ExportFormat::FloatPCM_32;
        case FileEncoding::FloatPCM_64: return wav::ExportFormat::FloatPCM_64;

        default: throw std::runtime_error ("This encoding not supported for writing WAVs.");
    }
}

} // namespace lst
