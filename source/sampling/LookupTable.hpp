
#ifndef LST_LookupTable_hpp
#define LST_LookupTable_hpp

#include <vector>

#include "../Buffer.hpp"

namespace lst
{

// wavetable generation functions for filling a LookupTable
class LookupTable;
enum class WaveShape
{
    SINE, COSINE, INVERTED_SINE, INVERTED_COSINE,
    TRIANGLE, TRIANGLE_ONE_QUARTER, TRIANGLE_HALF, TRIANGLE_THREE_QUARTERS,
    SAWTOOTH,
    SQUARE,
    RAMP
};

void GenerateSineTable (LookupTable & buffer);
void GenerateSineTable (LookupTable & buffer, double low, double high);
void GenerateCosineTable (LookupTable & buffer);
void GenerateCosineTable (LookupTable & buffer, double low, double high);
void GenerateInvertedSineTable (LookupTable & buffer);
void GenerateInvertedSineTable (LookupTable & buffer, double low, double high);
void GenerateInvertedCosineTable (LookupTable & buffer);
void GenerateInvertedCosineTable (LookupTable & buffer, double low, double high);

// not band-limited
void GenerateTriangleTable (LookupTable & buffer);
void GenerateTriangleTable (LookupTable & buffer, double phase);
void GenerateTriangleTable (LookupTable & buffer, double phase, double low, double high);

//not band-limited
void GenerateSquareTable (LookupTable & buffer);

//not band-limited
void GenerateSawtoothTable (LookupTable & buffer);

// won't quite make it to the end. end would be the next sample after the ramp
void GenerateRampTable (LookupTable & buffer, double start=0, double end=1);

void GenerateWavetable (WaveShape shape, LookupTable & buffer);

// interpolation strategies to choose from
double linearInterpolation (double sample, Buffer const & table);
double hermiteInterpolation (double sample, Buffer const & table);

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
    LookupTable (InterpolationStrategy);

    // blank table of a given size, no native sample rate, freq = 0
    LookupTable (int size, InterpolationStrategy);

    // initialize from a Buffer, no native sample rate, freq = 0
    LookupTable (Buffer const & samples, InterpolationStrategy);

    // initialize with Buffer and a sampling rate, freq = sr/length
    LookupTable (Buffer const & table, double sampleRate, InterpolationStrategy);

    // initialize with a moved Buffer and a sampling rate, freq = sr/length
    LookupTable (Buffer && samples, double sampleRate, InterpolationStrategy);

    double & operator[] (int sample);
    double const & operator[] (int sample) const;

    // interpolating read
    double amplitudeViaSample (double sample) const;
    double amplitudeViaPhase (double phase) const;
    double amplitudeViaPhaseReversePlayback (double phase) const;

    // Return underlying Buffer
    Buffer & buffer ();
    Buffer const & buffer () const;

    void Reset(); // zero-out

    void Resize (int tableSize);

    // useful for playing back at original speed at a different sample rate
    double freq() const; //  = sampleRate/tableSize
    double sampleRate() const;
    int size() const;

private:

    // throws std::invalid_argument
    void SetInterpolationStrategy (InterpolationStrategy is);
    // pointer to (probably interpolating) lookup function
    double (*lookup)(double sample, Buffer const & table);

    Buffer table;
    double frequency {0};
    double sampleRate_ {0};
};

} // namespace lst

#endif
