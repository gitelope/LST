
#include <LST/io/file/FileRead.hpp>
#include <cassert>
#include <algorithm>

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
int FileReader::sampleRate() const
{
    if (wavReader.sampleRate() > std::numeric_limits<int>::max())
    {
        throw FileReadError {"File sample rate is higher than max int value."};
    }
    return static_cast<int> (wavReader.sampleRate());
}
int64_t FileReader::frames() const {return wavReader.frames();}
int64_t FileReader::samples() const {return wavReader.samples();}

void FileReader::Read (LookupTable & table)
{
    table.SetSampleRate (sampleRate());

    const auto lengthInSamples {samples()};
    if (lengthInSamples > std::numeric_limits<int>::max())
    {
        throw FileReadError ("Too many samples to fit in a LookupTable.");
    }
    table.Resize (static_cast<int> (lengthInSamples));

    size_t samplesRead {0};
    try
    {
        samplesRead = wavReader.read (table.buffer().vector());
    }
    catch (wav::ReadError const & e)
    {
        throw FileReadError (e.what());
    }
    if (samplesRead != static_cast<size_t> (lengthInSamples))
    {
        throw FileReadError ("samplesRead != lengthInSamples");
    }
}

void FileReader::Read (LookupTable & A, LookupTable & B)
{
    A.SetSampleRate (wavReader.sampleRate());
    B.SetSampleRate (wavReader.sampleRate());

    if (frames() > std::numeric_limits<int>::max())
    {
        throw FileReadError ("Too many samples to fit in a LookupTable.");
    }
    const auto lengthInFrames {static_cast<int> (frames())};

    size_t framesRead {0};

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
            framesRead = wavReader.readFrames (arrays.data(), 2, static_cast<size_t> (lengthInFrames));
        }
        catch (wav::ReadError const & e)
        {
            throw FileReadError (e.what());
        }
        if (framesRead != static_cast<size_t> (lengthInFrames))
        {
            throw FileReadError ("framesRead != lengthInFrames");
        }
    }
}

void FileReader::Read (std::vector<LookupTable> & tables)
{
    const auto channels {static_cast<size_t> (this->channels())};
    if (tables.size() > channels)
    {
        throw FileReadError ("Too many channels requested.");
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
        throw FileReadError ("Too many samples to fit in a LookupTable.");
    }
    const auto channelsRequested {tables.size()};

    std::vector<double *> data;
    for (auto & table : tables)
    {
        table.SetSampleRate (sampleRate());

        table.Resize (static_cast<int> (lengthInFrames));
        data.emplace_back (table.buffer().data());
    }

    size_t framesRead {0};
    try
    {
        framesRead = wavReader.readFrames (data.data(), channelsRequested, static_cast<size_t> (lengthInFrames));
    }
    catch (wav::ReadError const & e)
    {
        throw FileReadError (e.what());
    }
    if (framesRead != static_cast<size_t> (lengthInFrames))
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
