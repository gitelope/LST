
#ifndef SUBTRACT_H
#define SUBTRACT_H

#include <vector>
#include <memory>
#include "Source.hpp"

using SharedSubtract = std::shared_ptr<class Subtract>;

class Subtract :  public Source
{
public:
    
    Subtract();
    Subtract(SharedSource & A, SharedSource & B);
    void SetInputs(SharedSource & A, SharedSource & B);
    
    /* Source ABC */
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<SharedSource> children() override;
    /* end Source */
    
private:
    
    void ComputeDifference(std::vector<double> const & A,
                    std::vector<double> const & B);
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    double sampleRate;
};

#endif
