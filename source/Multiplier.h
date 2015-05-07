#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include "Source.h"
#include <vector>
#include <memory>

class Multiplier : public Source{
public:
    
	Multiplier(SharedSource & A,
               SharedSource & B,
               std::size_t framesPerBuffer);
    
    //Source interface
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited;
    
	void Multiply(std::vector<double> const & A, std::vector<double> const & B);
};

#endif
