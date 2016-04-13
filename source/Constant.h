
#ifndef CONSTANT_H
#define CONSTANT_H

#include <vector>
#include "Source.h"

using SharedConstant = std::shared_ptr<class Constant>;

class Constant : public Source{
public:
    
	Constant(double value);
	double value();
    void SetValue(double value);
    
    //Source
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
	double mValue;
    std::vector<double> buffer;
};

#endif
