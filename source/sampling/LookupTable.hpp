
#ifndef LST_LookupTable_hpp
#define LST_LookupTable_hpp

#include <vector>

namespace lst
{

// wavetable generation functions for filling a LookupTable
class LookupTable;
enum class WaveShape{SINE, INVERTED_SINE, COSINE, INVERTED_COSINE};
void GenerateSineTable(LookupTable & buffer);
void GenerateCosineTable(LookupTable & buffer);
void GenerateInvertedSineTable(LookupTable & buffer);
void GenerateInvertedCosineTable(LookupTable & buffer);
void GenerateWavetable(WaveShape shape, LookupTable & buffer);

// interpolation strategies to choose from
double linearInterpolation(double sample, std::vector<double> const & table);
double hermiteInterpolation(double sample, std::vector<double> const & table);

// The period in seconds equals 1/frequency.
// If freq > 0, the table has been assigned a sample rate
// (and thus a frequency, which indirectly yields the period).
// This is useful for playing back at a given speed regardless
// of sample rate.

// LookupOscillator makes use of the frequency to accomplish this task.
// TabPlay ignores the frequency and plays back one source sample per
// output sample.

enum class InterpolationStrategy { linear, hermite };

class LookupTable
{
    
public:

    // empty table, no native sample rate, freq = 0
    LookupTable(InterpolationStrategy);

    // blank table of a given size, no native sample rate, freq = 0
    LookupTable(std::size_t size, InterpolationStrategy);
    
    // initialize from a vector, no native sample rate, freq = 0
    LookupTable(std::vector<double> const & samples, InterpolationStrategy);

    // load sample from disk with original sample rate, freq = sr/length
    // a FileReadError will be thrown if the read fails 
    LookupTable(std::string const & path, InterpolationStrategy);

    // initialize with vector and a sampling rate, freq = sr/length
    LookupTable(std::vector<double> const & table, double sampleRate, InterpolationStrategy);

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

    // throws std::invalid_argument
    void SetInterpolationStrategy(InterpolationStrategy is);
    // throws FileReadError
    bool InitializeWavetable(std::string const & path);
    void CopyArrayToTable(double const * const array, std::size_t length);
    // pointer to (probably interpolating) lookup function
    double (*lookup)(double sample, std::vector<double> const & table);

    std::vector<double> table;
    double frequency {0};
    double sampleRate_ {0};
};

class FileReadError : public std::runtime_error
{
public:
    FileReadError(const std::string& description)
    : std::runtime_error(description)
    { }
};

} // namespace lst

#endif
