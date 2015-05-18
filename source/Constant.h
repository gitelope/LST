
#ifndef CONSTANT_H
#define CONSTANT_H

#include <vector>
#include "Source.h"

class Constant : public Source{
public:
    
	Constant(double value, std::size_t framesPerBuffer);
	double value();
    void SetValue(double value);
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
	double mValue;
    std::vector<double> buffer;
};

#endif
