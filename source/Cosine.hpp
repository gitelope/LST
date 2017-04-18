

#ifndef Cosine_hpp
#define Cosine_hpp

#include "Source.hpp"
#include <vector>
//#include <memory>

using SharedCosine = std::shared_ptr<class Cosine>;

class Cosine : public Source {
    
public:
    
    //Cosine();
    Cosine(SharedSource & input);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
    //void SetInput(SharedSource & inputSignal);
    
private:
    
    SharedSource input;
    double sampleRate;
    std::vector<double> buffer;
    long long currentTimeInSamples;
    bool prepared;
};

#endif
