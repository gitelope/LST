

#ifndef Cosine_hpp
#define Cosine_hpp

#include "Source.hpp"
#include <vector>

class Cosine : public Source {
    
public:

    Cosine(Source * input);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    //void SetInput(Source * inputSignal);
    
private:
    
    Source * input;
    double sampleRate;
    std::vector<double> buffer;
};

#endif
