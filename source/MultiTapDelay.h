
#ifndef MultiTapDelay_h
#define MultiTapDelay_h

#include "Source.h"
#include "WritableTable.h"
#include <vector>
#include <memory>

/// Designed to supply upon demand one sound source to an arbitrary number of taps.

using SharedMultiTapDelay = std::shared_ptr<class MultiTapDelay>;

class MultiTapDelay{

public:
    
    MultiTapDelay();
    
    void RegisterSource(SharedSource & soundSource);
    void WriteInputToBuffer(std::vector<double> const & newSamples);
    void MovePlayHeadBackSamples(long samples);
    //this should be a double, no?
    void ReportDelayTapInSamples(double samples);
    void ReportDelayTapInSeconds(double samples);
    void Reset();
    
    //does not inherit from Source, yet these are similar to what
    //a Source would have
    void out(double tapLengthInSamples,
             std::vector<double> & buffer,
             unsigned long long int time);
    void out(SharedSource const & variableTapLengthInSamples,
             double sampleRate,
             std::vector<double> & buffer,
             unsigned long long int time);
    void ResetVisitedStatus();
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer);
    
private:
    
    void AdjustTableSize(double sampleRate);
    
    double tableLengthInSeconds, sampleRate;
    long writeLocation, mSizeOfLastBufferReadIn;
    bool alreadyVisited, prepared, tableEmpty;
    SharedSource mSource;
    WritableTable table;
    
    std::size_t framesPerBuffer; //to avoid infinite PrepareToPlay calls associated with cycles
};

#endif
