
#ifndef MultiTapDelay_h
#define MultiTapDelay_h

#include "Source.hpp"
#include "WritableTable.h"
#include <vector>
#include <memory>

/// Designed to supply upon demand one sound source to an arbitrary number of taps.

using SharedMultiTapDelay = std::shared_ptr<class MultiTapDelay>;

class MultiTapDelay : public Source {

public:
    
    MultiTapDelay();
    
    void RegisterSource(SharedSource & soundSource);
    void WriteInputToBuffer(std::vector<double> const & newSamples);
    void MovePlayHeadBackSamples(long samples);
    void ReportDelayTapInSamples(double samples);
    void ReportDelayTapInSeconds(double samples);
    void Reset();
    
    //does not inherit from Source, yet these are similar to what
    //a Source would have
    void out(double tapLengthInSamples,
             std::vector<double> & buffer);
    void out(SharedSource const & variableTapLengthInSamples,
             std::vector<double> & buffer);

    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    void Render(long long currentTimeInSamples) override;
    std::vector<double> out() const override; // no-op
    std::vector<Source *> children() override;
    
private:
    
    void AdjustTableSize(double sampleRate);
    
    double tableLengthInSeconds, sampleRate;
    long writeLocation;
    bool tableEmpty;
    SharedSource mSource;
    WritableTable table;
    
    std::size_t framesPerBuffer;
};

#endif
