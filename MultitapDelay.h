
#ifndef MultitapDelay_h
#define MultitapDelay_h

#include "SoundSource.h"
#include "BasicTable.h"

class MultitapDelay{
public:
    
    MultitapDelay();
    void RegisterSoundSource(SoundSource & soundSource);
    void WriteInputToBuffer(std::vector<double> const & newSamples);
    //this should be a double, no?
    void ReportDelayTapInSamples(double samples);
    
    //SoundSource
    std::vector<double> const & fillBuffer(double tapLengthInSamples, std::vector<double> & buffer);
    void ResetVisitedStatus();
    
private:
    
    int mWriteLocation;
    int mSizeOfLastBufferReadIn;
    bool mVisited;
    SoundSource * mSoundSource;
    BasicTable mWritableBuffer;
};

#endif
