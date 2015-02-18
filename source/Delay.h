
#ifndef DELAY_H
#define DELAY_H

#include "LookupTable.h"
#include "SoundSource.h"
#include "WritableTable.h"
#include <vector>
#include <memory>

class Delay : public SoundSource{
public:
    
    Delay(double delayTime, int maxDelayInSamples, std::size_t framesPerBuffer,
          double sampleRate, std::shared_ptr<SoundSource> & inputSignal);
    void WriteSamples(std::vector<double> const & newSamples);

    //SoundSource
	std::vector<double> const & out();
    void ResetVisitedStatus();
    //end SoundSource
    
private:
    
    std::size_t mWriteLocation; //location of write head in samples
	double mReadLocation; //location of read head in seconds
    WritableTable mTable;
    std::vector<double> buffer;
    std::shared_ptr<SoundSource> mSoundSource;
    bool alreadyVisited;
};

#endif
