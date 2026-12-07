// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_LookupTable_hpp
#define LST_LookupTable_hpp

#include <LST/Buffer.hpp>
#include <vector>

namespace lst
{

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

    // interpolating reads
    //
    // amplitudeViaSample: 0 <= sample < size();
    // asserts in debug; returns 0 in release.
    double amplitudeViaSample (double sample) const;
    double amplitudeViaPhase (double phase) const;
    double amplitudeViaPhaseReversePlayback (double phase) const;

    // Return underlying Buffer
    Buffer & buffer ();
    Buffer const & buffer () const;

    void Reset(); // zero-out

    void Resize (int tableSize);
    void SetSampleRate (double sampleRate);

    // useful for playing back at original speed at a different sample rate
    double freq() const; //  = sampleRate/tableSize
    double sampleRate() const;
    int size() const;

private:

    // throws std::invalid_argument
    void SetInterpolationStrategy (InterpolationStrategy strategy);
    // pointer to (probably interpolating) lookup function
    double (*lookup)(double sample, Buffer const & table);

    Buffer table;
    double frequency {0};
    double sampleRate_ {0};
};

} // namespace lst

#endif
