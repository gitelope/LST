
#ifndef SUBTRACT_H
#define SUBTRACT_H

#include <vector>
#include <memory>
#include "Source.hpp"

class Subtract :  public Source
{
public:
    
    Subtract();
    Subtract(Source * A, Source * B);
    void SetInputs(Source * A, Source * B);
    
    /* Source ABC */
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    /* end Source */
    
private:
    
    void ComputeDifference(std::vector<double> const & A,
                    std::vector<double> const & B);
    
    Source * sourceA;
    Source * sourceB;
    std::vector<double> buffer;
    double sampleRate;
};

#endif
