
#ifndef LST_MultiTapDelay_hpp
#define LST_MultiTapDelay_hpp

#include "Source.hpp"
#include "LookupTable.hpp"
#include <vector>

/// Designed to supply upon demand one sound source to an arbitrary number of taps.

namespace lst
{

class MultiTapDelay : public Source
{

public:
    
    MultiTapDelay(Source & input, InterpolationStrategy);
    void ReserveMaximumDelayInSeconds(double seconds);
    //void SetInput(Source & input);

    void WriteInputToBuffer(std::vector<double> const & newSamples);
    void MovePlayHeadBackSamples(long samples);
    void Reset();

    //does not inherit from Source, yet these are similar to what
    //a Source would have
    void out(double tapLengthInSamples,
             std::vector<double> & buffer);
    void out(Source const & variableTapLengthInSamples,
             std::vector<double> & buffer);
    
    // Source interface
    std::vector<double> out() const override; // no-op
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    void Render(long long currentTimeInSamples) override;
    std::vector<Source *> children() override;
    // end Source

private:

    size_t requiredTableSize(double sampleRate, size_t framesPerBuffer);

    double maximumDelayNeeded;
    long writeLocation;
    bool tableEmpty;
    Source & input;
    LookupTable table;

    double sampleRate;
};

} // namespace lst

#endif
