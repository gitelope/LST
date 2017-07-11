

#ifndef Sine_hpp
#define Sine_hpp

#include "Source.hpp"
#include <vector>

class Sine : public Source {

public:

    Sine(Source * input);

    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    //void SetInput(SharedSource & inputSignal);

private:

    Source * input;
    std::vector<double> buffer;
};

#endif
