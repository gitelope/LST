

#ifndef Sine_hpp
#define Sine_hpp

#include "Source.hpp"
#include <vector>

using SharedSine = std::shared_ptr<class Sine>;

class Sine : public Source {

public:

    Sine(SharedSource & input);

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
};

#endif
