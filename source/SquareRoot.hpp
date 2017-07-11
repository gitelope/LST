

#ifndef SquareRoot_hpp
#define SquareRoot_hpp

#include "Source.hpp"
#include <vector>

class SquareRoot : public Source {
    
public:

    SquareRoot(Source * input);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    //void SetInput(Source * inputSignal);
    
private:
    
    Source * input;
    std::vector<double> buffer;
};

#endif
