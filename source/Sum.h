#ifndef ADDER_H
#define ADDER_H

#include <vector>
#include <memory>
#include "Source.h"

class Sum :  public Source{
public:
	
    Sum();
    Sum(SharedSource & A, SharedSource & B);
    void SetInputs(SharedSource & A, SharedSource & B);

    /* Source ABC */
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    /* end Source */

private:
	
    void Add(std::vector<double> const & A,
             std::vector<double> const & B);
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
    double sampleRate;
};

#endif
