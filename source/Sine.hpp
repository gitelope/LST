

#ifndef Sine_hpp
#define Sine_hpp

#include "Source.h"
#include <vector>
//#include <memory>

using SharedSine = std::shared_ptr<class Sine>;

class Sine : public Source {

public:

    //Sine();
    Sine(SharedSource & input);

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
