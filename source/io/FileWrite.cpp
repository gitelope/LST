
#include "FileWrite.hpp"
#include <cmath>
#include <sndfile.hh>

namespace lst
{

void WriteToDisk (Buffer const & buffer, int channels, int sampleRate, std::string const & outFile)
{

    const int format = SF_FORMAT_WAV | SF_FORMAT_PCM_32;

    //const int format=SF_FORMAT_WAV | SF_FORMAT_FLOAT;
    //SF_FORMAT_PCM_32 vs SF_FORMAT_DOUBLE (64-bit) and SF_FORMAT_FLOAT (32-bit)

    SndfileHandle outfile (outFile.c_str(), SFM_WRITE, format, channels, sampleRate);
    if (!outfile) throw FileWriteError ("sound write failed");
    else
    {
        outfile.write (buffer.data(), static_cast<sf_count_t>(buffer.size()));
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

} // namespace lst
