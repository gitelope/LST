
#ifndef MultiTapDelay_h
#define MultiTapDelay_h

#include "Source.h"
#include "WritableTable.h"
#include <vector>
#include <memory>

/// Designed to supply upon demand one sound source to an arbitrary number of taps.

class MultiTapDelay{

public:
    
    MultiTapDelay();
    
    void RegisterSource(std::shared_ptr<Source> & soundSource);
    void WriteInputToBuffer(std::vector<double> const & newSamples);
    void MovePlayHeadBackSamples(long samples);
    //this should be a double, no?
    void ReportDelayTapInSamples(double samples);
    void Reset();
    
    //does not inherit from Source, yet these are similar to what
    //a Source would have
    void out(double tapLengthInSamples,
             std::vector<double> & buffer);
    void out(std::shared_ptr<Source> const & tapTimeInSamples,
             double sampleRate,
             std::vector<double> & buffer);
    void ResetVisitedStatus();
    
private:
    
    long writeLocation=0;
    long mSizeOfLastBufferReadIn=0;
    bool alreadyVisited=false;
    std::shared_ptr<Source> mSource;
    std::shared_ptr<Source> tapTime;
    WritableTable table;
};

#endif
