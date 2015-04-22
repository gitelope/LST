#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include "Source.h"
#include <vector>
#include <memory>
#include "BufferSizeObserver.h"

class Multiplier : public Source, public BufferSizeObserver{
public:
    
	Multiplier(SharedSource & A,
               SharedSource & B,
               std::size_t framesPerBuffer);
    
    //Source interface
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
    //BufferSizeObserver
    void SetFramesPerBuffer(std::size_t newFPB) override;
    //end BufferSizeObserver
    
private:
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited;
    
	void Multiply(std::vector<double> const & A, std::vector<double> const & B);
};

#endif
