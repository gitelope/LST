
#ifndef LookupTable_hpp
#define LookupTable_hpp

#include <vector>
#include <cmath>

// wavetable generation functions for filling a LookupTable
class LookupTable;
enum class WaveShape{SINE, INVERTED_SINE, COSINE, INVERTED_COSINE};
void GenerateSineTable(LookupTable & buffer);
void GenerateCosineTable(LookupTable & buffer);
void GenerateInvertedSineTable(LookupTable & buffer);
void GenerateInvertedCosineTable(LookupTable & buffer);
void GenerateWavetable(WaveShape shape, LookupTable & buffer);


// The period in seconds equals 1/frequency.
// If freq > 0, the table has been assigned a sample rate
// (and thus a frequency, which indirectly yields the period).
// This is useful for playing back at a given speed regardless
// of sample rate.

// LookupOscillator makes use of the frequency to accomplish this task.
// TabPlay ignores the frequency and plays back one source sample per
// output sample.

class LookupTable
{
    
public:

    // empty table, no native sample rate, freq = 0
    LookupTable();

    // blank table of a given size, no native sample rate, freq = 0
    LookupTable(std::size_t size);
    
    // initialize from a vector, no native sample rate, freq = 0
    LookupTable(std::vector<double> const & samples);

    // load sample from disk with original sample rate, freq = sr/length
    // a FileReadErrorException will be thrown if the read fails 
    LookupTable(std::string const & path);

    // initialize with vector and a sampling rate, freq = sr/length
    LookupTable(std::vector<double> const & table, double sampleRate);

    void Reset(); // zero-out
    void Resize(std::size_t tableSize);
    void WriteSample(std::size_t sample, double amplitude);

    // useful for playing back at original speed at a different sample rate
    double freq() const; //  = sampleRate/tableSize
    double sampleRate() const;
    std::size_t size() const;

    // table lookup
    // performs interpolation
    double amplitudeViaPhase(double phase) const;
    double amplitudeViaPhaseReversePlayback(double phase) const;
    double amplitudeViaSample(double sample) const;
    // no interpolation
    double amplitudeViaWholeNumberSample(std::size_t sample) const;

private:

    bool InitializeWavetable(std::string const & path);
    void CopyArrayToTable(double const * const array, std::size_t length);
    double linearInterpolation(double sample, std::vector<double> const & table) const;

    std::vector<double> table;
    double frequency, sampleRate_;
};

class FileReadError : public std::runtime_error
{
public:
    FileReadError(const std::string& description)
    : std::runtime_error(description)
    { }
};

#endif
