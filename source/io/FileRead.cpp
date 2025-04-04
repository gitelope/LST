
#include <cassert>
#include "FileRead.hpp"

namespace lst
{

LookupTable readFromDisk (std::string const & path, InterpolationStrategy is)
{
    SNDFILE * infile;
    SF_INFO sfinfo;

    // path is dir plus file name
    if (! (infile = sf_open (path.c_str(), SFM_READ, &sfinfo)))
    {
        throw FileReadError (std::string (sf_strerror (nullptr)) + " [" + path + "]");
    }

    const auto frames = sfinfo.frames;
    const int sampleRate = sfinfo.samplerate;
    const int channels = sfinfo.channels;

    Buffer buffer (static_cast<int> (frames));

    if (channels == 1)
    {
        // samples to read = frames for mono file:
        const sf_count_t samplesRead = sf_read_double (infile, buffer.data(), frames);
        sf_close (infile);
        assert (samplesRead == frames);
    }
    else
    {
        const auto lengthInSamples {frames * channels};
        std::vector<double> multichannel (static_cast<size_t>(lengthInSamples));

        // sf_read_double's  third parameter is number of *samples* to read
        // sf_readf_double's third parameter is number of *frames*  to read
        const sf_count_t samplesRead = sf_read_double (infile, multichannel.data(), lengthInSamples);
        sf_close (infile);
        assert (samplesRead == lengthInSamples);

        ReadMono (buffer, multichannel, channels);
    }

    return LookupTable (std::move (buffer), sampleRate, is);
}

FileReader::FileReader (std::string const & filePath)
{
    SNDFILE * infile;
    SF_INFO sfinfo;

    if (! (infile = sf_open (filePath.c_str(), SFM_READ, &sfinfo)))
    {
        throw FileReadError (std::string (sf_strerror (nullptr)) + " [" + filePath + "]");
    }

    frames_ = sfinfo.frames;
    sampleRate_  = sfinfo.samplerate;
    channels_  = sfinfo.channels;

    const auto totalSamples = frames() * channels();

    samples.resize (static_cast<size_t>(totalSamples), 0);

    const sf_count_t sampleRead = sf_read_double (infile, samples.data(), totalSamples);
    sf_close (infile);
    assert (sampleRead == totalSamples);
}
int FileReader::channels() const
{
    return channels_;
}
int FileReader::sampleRate() const
{
    return sampleRate_;
}
sf_count_t FileReader::frames() const
{
    return frames_;
}

lst::LookupTable FileReader::getChannel (int channel, lst::InterpolationStrategy interpolationStrategy)
{
    if (channel < 0 || channel > channels() - 1)
        throw std::invalid_argument("FileReader::getChannel(): channel must be between 0 and " + std::to_string(channels()-1));

    const int N = static_cast<int>(frames());

    Buffer buffer (N);

    for (int frame=0; frame < N; ++frame)
    {
        buffer [frame] = samples [static_cast<size_t> (frame * channels() + channel)];
    }

    return LookupTable (std::move (buffer), sampleRate(), interpolationStrategy);
}

lst::LookupTable FileReader::getMono (lst::InterpolationStrategy interpolationStrategy)
{
    Buffer monoBuffer (static_cast<int> (frames()));
    ReadMono (monoBuffer, samples, channels());
    return LookupTable (std::move (monoBuffer), sampleRate(), interpolationStrategy);
}

void ReadMono (Buffer & mono, std::vector<double> const & multichannel, int channels)
{
    const auto N = mono.size();

    for (int frame = 0; frame < N; ++frame)
    {
        double sum {0};
        const int n = frame * channels;

        for (int channel = 0; channel < channels; ++channel)
        {
            sum += multichannel[static_cast<size_t>(n + channel)];
        }

        mono[frame] = sum / channels;
    }
}

} // namespace lst
