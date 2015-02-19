
#ifndef MultiTapDelay_h
#define MultiTapDelay_h

#include "SoundSource.h"
#include "WritableTable.h"
#include <vector>
#include <memory>

/// Designed to supply upon demand one sound source to an arbitrary number of taps.

class MultiTapDelay{

public:
    
    MultiTapDelay();
    
    void RegisterSoundSource(std::shared_ptr<SoundSource> & soundSource);
    void WriteInputToBuffer(std::vector<double> const & newSamples);
    void MovePlayHeadBackSamples(long samples);
    //this should be a double, no?
    void ReportDelayTapInSamples(double samples);
    void Reset();
    
    //does not inherit from SoundSource, yet these are similar to what
    //a SoundSource would have
    void out(double tapLengthInSamples,
             std::vector<double> & buffer);
    void out(std::shared_ptr<SoundSource> const & tapTimeInSamples,
             double sampleRate,
             std::vector<double> & buffer);
    void ResetVisitedStatus();
    
private:
    
    long writeLocation;
    long mSizeOfLastBufferReadIn;
    bool alreadyVisited;
    std::shared_ptr<SoundSource> mSoundSource;
    std::shared_ptr<SoundSource> tapTime;
    WritableTable table;
};

#endif
