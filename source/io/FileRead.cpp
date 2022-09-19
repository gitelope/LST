
#include "FileRead.hpp"

#include "sndfile.h"

namespace lst
{

lst::LookupTable readFromDisk (std::string const & path, lst::InterpolationStrategy is)
{
    SNDFILE * infile;
    SF_INFO sfinfo;

    // path is dir plus file name
    if (! (infile = sf_open (path.c_str(), SFM_READ, &sfinfo)))
    {
        throw FileReadError(std::string(sf_strerror (NULL)) + " [" + path + "]");
    }

    //cout << "Successful read of " << filePath << endl;
    //cout << "channels: " << sfinfo.channels
    //<< ", sample rate: " << sfinfo.samplerate
    //<< ", format: " << sfinfo.format
    //<< ", frames: " << sfinfo.frames << endl;

    const auto tableSize = sfinfo.frames;
    const double sampleRate = sfinfo.samplerate;
    std::vector<double> table (static_cast<size_t>(tableSize));

    //While there are.frames in the input file, read them.
    sf_read_double (infile, table.data(), tableSize);

    sf_close(infile);

    return lst::LookupTable (std::move(table), sampleRate, is);
}

} // namespace lst
