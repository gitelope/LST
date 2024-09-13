
#ifndef LST_MultiTapDelay_hpp
#define LST_MultiTapDelay_hpp

#include "../Source.hpp"
#include "../sampling/LookupTable.hpp"
#include <vector>

/// Designed to supply upon demand one sound source to an arbitrary number of taps.

namespace lst
{

class MultiTapDelay : public Source
{

public:

    MultiTapDelay (Source & input, InterpolationStrategy);
    void ReserveMaximumDelayInSeconds (double seconds);
    void Reset();

    // Does not inherit from Source, yet these are similar to what
    // a Source would have.
    void out (double tapLengthInSamples,
              Buffer & buffer,
              int samplesRequested);

    void out (Source const & variableTapLengthInSamples,
              Buffer & buffer,
              int samplesRequested);

    // Source interface
    Buffer const & out() const override; // no-op
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    void Render (long long currentTimeInSamples, int samplesRequested) override;
    std::vector<Source *> children() override;
    // end Source

private:

    int requiredTableSize (double sampleRate, int framesPerBuffer);
    void WriteInputToBuffer (Buffer const & newSamples, int samplesRequested);

    double maximumDelayNeeded {0};
    int writeLocation {0};
    int readZero {0};
    bool tableEmpty {true};
    Source & input;
    LookupTable table;

    // Addressed recent warning about returning reference to local temporary object.
    // Won't actually be called in any useful scenarios except maybe testing.
    // shrink_to_fit() called in the ctor.
    // Made static so there will only be one instance in memory.
    static Buffer emptyBuffer;

    double sampleRate {0};
};

} // namespace lst

#endif
