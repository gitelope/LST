

#ifndef LST_FileRead_hpp
#define LST_FileRead_hpp

#include <vector>
#include <string>

#include "sndfile.h"

#include "../sampling/LookupTable.hpp"

namespace lst
{

/// Read file into lookup table.
/// Multi-channel files are converted to mono.
/// Throws FileReadError if unable to read file.
LookupTable readFromDisk (std::string const & path, InterpolationStrategy);

class FileReadError : public std::runtime_error
{
public:
    FileReadError(const std::string& description)
    : std::runtime_error(description)
    { }
};

class FileReader
{

public:

    FileReader (std::string const & filePath);

    int channels () const;
    int sampleRate () const;
    sf_count_t frames () const; // total samples = frames * channels

    /*
    Buffer & getChannel (int n);
    Buffer const & getChannel (int n) const;
     */

    LookupTable getChannel (int channel, InterpolationStrategy);
    LookupTable getMono (InterpolationStrategy);

private:

    int channels_ {0};
    int sampleRate_ {0};

    // sndfile.h: "sf_count_t will be a 64 bit value when the underlying OS allows 64 bit file offsets."
    sf_count_t frames_;

    // all the samples from the file. interleaved if more than 2 channel.
    std::vector<double> samples;

    // separate Buffers for all the channels, created at construction time
    // std::vector<Buffer> channelData;
};

// used by FileReader and readFromDisk to mixdown multichannel audio into mono
void ReadMono (Buffer & mono, std::vector<double> const & multichannel, int channels);

} // namespace lst

#endif
