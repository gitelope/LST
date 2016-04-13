
#ifndef __LST__Subtract__
#define __LST__Subtract__

#include <vector>
#include <memory>
#include "Source.h"

using SharedSubtract = std::shared_ptr<class Subtract>;

class Subtract :  public Source{
public:
    
    Subtract();
    Subtract(SharedSource & A, SharedSource & B);
    void SetInputs(SharedSource & A, SharedSource & B);
    
    /* Source ABC */
    std::vector<double> const & out( unsigned long long int time ) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    /* end Source */
    
private:
    
    void ComputeDifference(std::vector<double> const & A,
                    std::vector<double> const & B);
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
    double sampleRate;
};

#endif /* defined(__LST__Subtract__) */
