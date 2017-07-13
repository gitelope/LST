
#ifndef MultiTapDelay_h
#define MultiTapDelay_h

#include "Source.hpp"
#include "LookupTableNew.hpp"
#include <vector>
#include <memory>

/// Designed to supply upon demand one sound source to an arbitrary number of taps.

class MultiTapDelay : public Source {

public:
    
    MultiTapDelay();
    
    void RegisterSource(Source * soundSource);
    void WriteInputToBuffer(std::vector<double> const & newSamples);
    void MovePlayHeadBackSamples(long samples);
    void ReserveMaximumDelayInSeconds(double seconds);
    void Reset();

    //does not inherit from Source, yet these are similar to what
    //a Source would have
    void out(double tapLengthInSamples,
             std::vector<double> & buffer);
    void out(Source const & variableTapLengthInSamples,
             std::vector<double> & buffer);
    
    // from the Source ABC's interface
    std::vector<double> out() const override; // no-op
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    void Render(long long currentTimeInSamples) override;
    std::vector<Source *> children() override;

private:

    size_t requiredTableSize();

    double maximumDelayNeeded, sampleRate;
    long writeLocation;
    bool tableEmpty;
    Source * source;
    LookupTableNew table;

    std::size_t framesPerBuffer;
};

#endif
