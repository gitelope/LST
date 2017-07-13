
#ifndef LookupTableNew_hpp
#define LookupTableNew_hpp

#include <vector>
#include <cmath>

// wavetable generation functions for filling a LookupTable
class LookupTableNew;
enum class WaveShape{SINE, INVERTED_SINE, COSINE, INVERTED_COSINE};
void GenerateSineTable(LookupTableNew & buffer);
void GenerateCosineTable(LookupTableNew & buffer);
void GenerateInvertedSineTable(LookupTableNew & buffer);
void GenerateInvertedCosineTable(LookupTableNew & buffer);
void GenerateWavetable(WaveShape shape, LookupTableNew & buffer);


// The period in seconds equals 1/frequency.
// If freq > 0, the table has been assigned a sample rate
// (and thus a frequency, which indirectly yields the period).
// This is useful for playing back at a given speed regardless
// of sample rate.

// LookupOscillator makes use of the frequency to accomplish this task.
// TabPlay ignores the frequency and plays back one source sample per
// output sample.

class LookupTableNew
{
    
public:

    // empty table, no native sample rate, freq = 0
    LookupTableNew();

    // blank table of a given size, no native sample rate, freq = 0
    LookupTableNew(std::size_t size);
    
    // initialize from a vector, no native sample rate, freq = 0
    LookupTableNew(std::vector<double> const & samples);

    // load sample from disk with original sample rate, freq = sr/length
    LookupTableNew(std::string const & path);

    // initialize with vector and a sampling rate, freq = sr/length
    LookupTableNew(std::vector<double> const & table, double sampleRate);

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

    bool InitializeWavetable(char const * const path);
    void CopyArrayToTable(double const * const array, std::size_t length);
    double linearInterpolation(double sample, std::vector<double> const & table) const;

    std::vector<double> table;
    double frequency, sampleRate_;
};

#endif
