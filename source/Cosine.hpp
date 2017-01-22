

#ifndef Cosine_hpp
#define Cosine_hpp

#include "Source.h"
#include <vector>
//#include <memory>

using SharedCosine = std::shared_ptr<class Cosine>;

class Cosine : public Source {
    
public:
    
    //Cosine();
    Cosine(SharedSource & input);
    
    //Source interface
    std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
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
