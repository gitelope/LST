// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/io/file/FileWrite.hpp>
#include <wav-plus-plus/Writer.hpp>
#include <algorithm>
#include <cmath>

namespace lst
{

wav::ExportFormat fileEncodingToWavPlusPlusExportFormat (FileEncoding);
FileWriteErrorCode wavPlusPlusErrorCategoryToFileWriteErrorCode (wav::WriteErrorCategory);

void WriteWAV (Buffer const & buffer, std::uint16_t channels, std::uint32_t sampleRate, FileEncoding encoding, std::filesystem::path const & outFile)
{
    try
    {
        wav::Writer writer {outFile, fileEncodingToWavPlusPlusExportFormat (encoding), sampleRate, channels};
        writer.write (buffer.data(), static_cast<std::size_t> (buffer.size()));

        // Called explicitly so that a failure to flush, finalize the header, or
        // close the file is reported. (The destructor would swallow it.)
        writer.Close();
    }
    catch (wav::WriteError const & e)
    {
        throw FileWriteError (e.what(), wavPlusPlusErrorCategoryToFileWriteErrorCode (e.category()));
    }
}

void Normalize (Buffer & buffer)
{
    double max {0};
    for (auto sample : buffer)
    {
        max = std::max (max, std::abs (sample));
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
    }
    // Reached by a value with no case above—an enum member missing from the
    // switch (which -Wswitch warns about), or a value that is not part of the enum.
    throw FileWriteError ("lst::fileEncodingToWavPlusPlusExportFormat: no case for FileEncoding value "
                          + std::to_string (static_cast<int> (encoding)) + ".",
                          FileWriteErrorCode::InternalError);
}

FileWriteErrorCode wavPlusPlusErrorCategoryToFileWriteErrorCode (wav::WriteErrorCategory wavPlusPlusErrorCategory)
{
    switch (wavPlusPlusErrorCategory)
    {
        case wav::WriteErrorCategory::FileOpenFailure:
            return FileWriteErrorCode::FileOpenFailure;

        case wav::WriteErrorCategory::IOFailure:
            return FileWriteErrorCode::IOFailure;

        case wav::WriteErrorCategory::InvalidArgument:
            return FileWriteErrorCode::InvalidArgument;

        case wav::WriteErrorCategory::WriteWouldExceedWAVSizeLimit:
            return FileWriteErrorCode::WouldExceedSizeLimit;

        case wav::WriteErrorCategory::InternalError:
            return FileWriteErrorCode::InternalError;

        // No default case means that when a category is added to
        // wav::WriteErrorCategory but not to this switch,
        // it will be caught by -Wswitch.
    }
    // Category is either:
    // - a defined member of the enum not covered by the above switch
    // - not a defined member of the enum (perhaps arriving from a cast)
    //
    // An lst::FileWriteErrorCode is returned in lieu of throwing an
    // lst::FileWriteError with this code b/c this function is being
    // used to translate a WAV++ WriteErrorCategory to an LST
    // FileWriteErrorCode for use in an exception being constructed at an
    // outer scope, which will use the existing WAV++ error description.
    // Throwing here would require passing in that error description or
    // replacing it with a new one.
    return FileWriteErrorCode::InternalError;
}

} // namespace lst
