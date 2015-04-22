
#ifndef CONSTANT_H
#define CONSTANT_H

#include <vector>
#include "Source.h"
#include "BufferSizeObserver.h"

class Constant : public Source, public BufferSizeObserver{
public:
    
	Constant(double value, std::size_t framesPerBuffer);
	double value();
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
    void SetFramesPerBuffer(std::size_t newFPB) override;
    
private:
    
	double mValue;
    std::vector<double> buffer;
};

#endif
