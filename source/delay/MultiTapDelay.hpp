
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

    void MovePlayHeadBackSamples (long samples);
    void Reset();

    //does not inherit from Source, yet these are similar to what
    //a Source would have
    void out (double tapLengthInSamples,
              std::vector<double> & buffer,
              size_t samplesRequested);

    void out (Source const & variableTapLengthInSamples,
              std::vector<double> & buffer,
              size_t samplesRequested);

    // Source interface
    std::vector<double> out() const override; // no-op
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    void Render (long long currentTimeInSamples, size_t samplesRequested) override;
    std::vector<Source *> children() override;
    // end Source

private:

    size_t requiredTableSize (double sampleRate, size_t framesPerBuffer);
    void WriteInputToBuffer (std::vector<double> const & newSamples, size_t samplesRequested);

    double maximumDelayNeeded {0};
    long writeLocation {0};
    bool tableEmpty {true};
    Source & input;
    LookupTable table;

    double sampleRate {0};
};

} // namespace lst

#endif
