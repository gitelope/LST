#ifndef ADD_H
#define ADD_H

#include <vector>
#include <memory>
#include "Source.h"

using SharedAdd = std::shared_ptr<class Add>;

class Add :  public Source
{
public:
	
    Add();
    Add(SharedSource & A, SharedSource & B);
    void SetInputs(SharedSource & A, SharedSource & B);

    /* Source ABC */
	std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    /* end Source */

private:
	
    void ComputeSum(std::vector<double> const & A,
             std::vector<double> const & B);
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    long long currentTimeInSamples;
    bool prepared;
    double sampleRate;
};

#endif
