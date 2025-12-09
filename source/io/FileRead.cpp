
#include <cassert>
#include <algorithm>
#include "FileRead.hpp"

namespace lst
{

FileReader::FileReader (std::string const & filePath)
try
:wavReader {filePath}
{}
catch (wav::ReadError const & e)
{
    throw FileReadError (e.what());
}

int FileReader::channels() const {return wavReader.channels();}
int FileReader::sampleRate() const {return wavReader.sampleRate();}
int64_t FileReader::frames() const {return wavReader.frames();}
int64_t FileReader::samples() const {return wavReader.samples();}

void FileReader::Read (LookupTable & table)
{
    table.SetSampleRate (wavReader.sampleRate());

    const auto lengthInSamples {wavReader.samples()};
    table.Resize (lengthInSamples);

    size_t samplesRead {0};
    try
    {
        samplesRead = wavReader.read (table.buffer().vector());
    }
    catch (wav::ReadError const & e)
    {
        throw FileReadError (e.what());
    }
    if (samplesRead != lengthInSamples)
    {
        throw FileReadError ("samplesRead != lengthInSamples");
    }
}

void FileReader::Read (LookupTable & A, LookupTable & B)
{
    A.SetSampleRate (wavReader.sampleRate());
    B.SetSampleRate (wavReader.sampleRate());

    const auto lengthInFrames {wavReader.frames()};
    const auto channels {wavReader.channels()};

    size_t framesRead {0};

    if (channels == 1)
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
    else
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
            framesRead = wavReader.read (arrays.data(), 2, lengthInFrames);
        }
        catch (wav::ReadError const & e)
        {
            throw FileReadError (e.what());
        }
        if (framesRead != lengthInFrames)
        {
            throw FileReadError ("framesRead != lengthInFrames");
        }
    }
}

void FileReader::Read (std::vector<LookupTable> & tables)
{
    if (tables.size() > channels())
    {
        throw FileReadError ("Too many channels requested.");
    }

    // If vector is empty, resize it to the number of
    // channels in the file:
    if (tables.size() == 0)
    {
        tables.resize (wavReader.channels(), InterpolationStrategy::hermite);
    }

    const auto lengthInFrames {wavReader.frames()};
    const auto channelsRequested {tables.size()};

    std::vector<double *> data;
    for (auto & table : tables)
    {
        table.SetSampleRate (wavReader.sampleRate());

        table.Resize (lengthInFrames);
        data.emplace_back (table.buffer().data());
    }

    size_t framesRead {0};
    try
    {
        framesRead = wavReader.read (data.data(), channelsRequested, lengthInFrames);
    }
    catch (wav::ReadError const & e)
    {
        throw FileReadError (e.what());
    }
    if (framesRead != lengthInFrames)
    {
        throw FileReadError ("framesRead != lengthInFrames");
    }
}

LookupTable readMono (std::string const & filepath, InterpolationStrategy interpolation)
{
    FileReader reader {filepath};
    LookupTable table (interpolation);
    reader.Read (table);
    return table;
}

std::pair<LookupTable, LookupTable> readStereo (std::string const & filepath, InterpolationStrategy interpolation)
{
    FileReader reader {filepath};

    LookupTable A (interpolation);
    LookupTable B (interpolation);

    reader.Read (A,B);

    return {std::move (A), std::move (B)};
}

/*
LookupTable FileReader::readMono (InterpolationStrategy interpolation)
{
    LookupTable table (interpolation);
    Read (table);
    return table;
}
// Currently, as WAV++ is implemented, this function ends up grabbing the first two channels in a file.
// If file is mono, I believe an exception will be thrown by WAV++ since more than 1 channels is being requested.
// Also, is "getStereo" a good name if it takes the first 2 channels of a 3+ channel WAV file?
// Something like this:
// const auto [L, R] = fileReader.getStereo (InterpolationStrategy::hermite);
// could be replaced by:
// LookupTable L {InterpolationStrategy::hermite};
// LookupTable R {InterpolationStrategy::hermite};
// fileReader.read (L,R);
std::pair<LookupTable, LookupTable> FileReader::getStereo (InterpolationStrategy interpolation)
{
    LookupTable A (interpolation);
    LookupTable B (interpolation);

    read (A,B);

    return {std::move (A), std::move (B)};
}
std::vector<LookupTable> FileReader::getAll (InterpolationStrategy interpolation)
{
    std::vector<LookupTable> tables (wavReader.channels(), interpolation);
    read (tables);
    return tables;
}
*/

/*
void FileReader::Close()
{
    wavReader.Close(); <-- does not exist yet
}
 */

} // namespace lst
