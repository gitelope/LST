
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include <memory>
#include "Source.h"

using SharedMonoToStereo = std::shared_ptr<class MonoToStereo>;

class MonoToStereo : public Source{

public:    
    MonoToStereo(SharedSource & monoSource);
	
    //Source interface
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    SharedSource source;
	std::vector<double> interlacedStereoBuffer;
    bool alreadyVisited, prepared;
    double sampleRate;
};

#endif
