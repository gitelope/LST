// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/io/file/FileRead.hpp>
#include <wav-plus-plus/Reader.hpp>
#include <cassert>
#include <algorithm>
#include <limits>

namespace lst
{

FileReadErrorCode wavPlusPlusErrorCategoryToFileReadErrorCode (wav::ReadErrorCategory);

FileReader::FileReader (std::filesystem::path const & filepath)
try
:wavReader {std::make_unique<wav::Reader> (filepath)}
{}
catch (wav::ReadError const & e)
{
    throw FileReadError (e.what(), wavPlusPlusErrorCategoryToFileReadErrorCode (e.category()));
}

// Defaulted here, where wav::Reader is complete, rather than in the header,
// where it's only forward-declared. Destroying or move-assigning a
// FileReader deletes its wav::Reader, which needs the full definition.
// Keeping these here means projects using LST never compile that code
// themselves, and so never need WAV++'s headers.
//
// The move constructor deletes nothing and could be defaulted in the header,
// but is kept with the other two for consistency.
FileReader::~FileReader() = default;
FileReader::FileReader (FileReader &&) noexcept = default;
FileReader & FileReader::operator= (FileReader &&) noexcept = default;

int FileReader::channels() const {return wavReader->channels();}
double FileReader::sampleRate() const {return wavReader->sampleRate();}
std::int64_t FileReader::frames() const {return wavReader->frames();}
std::int64_t FileReader::samples() const {return wavReader->samples();}

void FileReader::Read (LookupTable & table)
{
    table.SetSampleRate (sampleRate());

    const auto lengthInSamples {samples()};
    if (lengthInSamples > std::numeric_limits<int>::max())
    {
        throw FileReadError ("Too many samples to fit in a LookupTable.", FileReadErrorCode::ExceedsSizeLimit);
    }
    table.Resize (static_cast<int> (lengthInSamples));

    std::size_t samplesRead {0};
    try
    {
        samplesRead = wavReader->read (table.buffer().vector());
    }
    catch (wav::ReadError const & e)
    {
        throw FileReadError (e.what(), wavPlusPlusErrorCategoryToFileReadErrorCode (e.category()));
    }
    if (samplesRead != static_cast<std::size_t> (lengthInSamples))
    {
        throw FileReadError ("samplesRead != lengthInSamples", FileReadErrorCode::InternalError);
    }
}

void FileReader::Read (LookupTable & A, LookupTable & B)
{
    A.SetSampleRate (sampleRate());
    B.SetSampleRate (sampleRate());

    if (frames() > std::numeric_limits<int>::max())
    {
        throw FileReadError ("Too many samples to fit in a LookupTable.", FileReadErrorCode::ExceedsSizeLimit);
    }
    const auto lengthInFrames {static_cast<int> (frames())};

    std::size_t framesRead {0};

    if (channels() == 1) // read single channel and copy to both tables
    {
        Read (A);

        // copy A to B
        B.Resize (lengthInFrames);
        assert (A.size() == lengthInFrames);
        for (int i=0; i < lengthInFrames; ++i)
        {
            B[i] = A[i];
        }
    }
    else // read first two channels
    {
        A.Resize (lengthInFrames);
        B.Resize (lengthInFrames);

        std::vector<double *> arrays
        {
            A.buffer().data(),
            B.buffer().data()
        };

        try
        {
            framesRead = wavReader->readFrames (arrays.data(), 2, static_cast<std::size_t> (lengthInFrames));
        }
        catch (wav::ReadError const & e)
        {
            throw FileReadError (e.what(), wavPlusPlusErrorCategoryToFileReadErrorCode (e.category()));
        }
        if (framesRead != static_cast<std::size_t> (lengthInFrames))
        {
            throw FileReadError ("framesRead != lengthInFrames", FileReadErrorCode::InternalError);
        }
    }
}

void FileReader::Read (std::vector<LookupTable> & tables)
{
    const auto channels {static_cast<std::size_t> (this->channels())};
    if (tables.size() > channels)
    {
        throw FileReadError ("Too many channels requested.", FileReadErrorCode::InvalidArgument);
    }

    // If vector is empty, resize it to the number of
    // channels in the file:
    if (tables.size() == 0)
    {
        tables.resize (channels, InterpolationStrategy::hermite);
    }

    const auto lengthInFrames {frames()};
    if (lengthInFrames > std::numeric_limits<int>::max())
    {
        throw FileReadError ("Too many samples to fit in a LookupTable.", FileReadErrorCode::ExceedsSizeLimit);
    }
    const auto channelsRequested {tables.size()};

    std::vector<double *> data;
    for (auto & table : tables)
    {
        table.SetSampleRate (sampleRate());

        table.Resize (static_cast<int> (lengthInFrames));
        data.emplace_back (table.buffer().data());
    }

    std::size_t framesRead {0};
    try
    {
        framesRead = wavReader->readFrames (data.data(), channelsRequested, static_cast<std::size_t> (lengthInFrames));
    }
    catch (wav::ReadError const & e)
    {
        throw FileReadError (e.what(), wavPlusPlusErrorCategoryToFileReadErrorCode (e.category()));
    }
    if (framesRead != static_cast<std::size_t> (lengthInFrames))
    {
        throw FileReadError ("framesRead != lengthInFrames", FileReadErrorCode::InternalError);
    }
}

LookupTable readMono (std::filesystem::path const & filepath, InterpolationStrategy interpolation)
{
    FileReader reader {filepath};
    LookupTable table (interpolation);
    reader.Read (table);
    return table;
}

std::pair<LookupTable, LookupTable> readStereo (std::filesystem::path const & filepath, InterpolationStrategy interpolation)
{
    FileReader reader {filepath};

    LookupTable A (interpolation);
    LookupTable B (interpolation);

    reader.Read (A,B);

    return {std::move (A), std::move (B)};
}

FileReadErrorCode wavPlusPlusErrorCategoryToFileReadErrorCode (wav::ReadErrorCategory wavPlusPlusErrorCategory)
{
    switch (wavPlusPlusErrorCategory)
    {
        case wav::ReadErrorCategory::FileOpenFailure:
            return FileReadErrorCode::FileOpenFailure;

        case wav::ReadErrorCategory::IOFailure:
            return FileReadErrorCode::IOFailure;

        case wav::ReadErrorCategory::InvalidFile:
            return FileReadErrorCode::InvalidFile;

        case wav::ReadErrorCategory::UnsupportedFormat:
            return FileReadErrorCode::UnsupportedFormat;

        case wav::ReadErrorCategory::InvalidArgument:
            return FileReadErrorCode::InvalidArgument;

        case wav::ReadErrorCategory::InternalError:
            return FileReadErrorCode::InternalError;

        // No default case means that when a category is added to
        // wav::ReadErrorCategory but not to this switch,
        // it will be caught by -Wswitch.
    }
    // Category is either:
    // - a defined member of the enum not covered by the above switch
    // - not a defined member of the enum (perhaps arriving from a cast)
    //
    // An lst::FileReadErrorCode is returned in lieu of throwing an
    // lst::FileReadError with this code b/c this function is being
    // used to translate a WAV++ ReadErrorCategory to an LST
    // FileReadErrorCode for use in an exception being constructed at an
    // outer scope, which will use the existing WAV++ error description.
    // Throwing here would require passing in that error description or
    // replacing it with a new one.
    return FileReadErrorCode::InternalError;
}

} // namespace lst
