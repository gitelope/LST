
#ifndef LST_VariableLowpass_hpp
#define LST_VariableLowpass_hpp

#include "../../Source.hpp"
#include "../../Buffer.hpp"

namespace lst
{

class VariableLowpass : public Source
{

public:

    VariableLowpass (Source & input, Source & cutoff);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Source & input;
    Source & cutoff;

    double fs {0}; // sample rate

    double d {0};

    Buffer output;

    std::vector<Source *> children_ {&input, &cutoff};
};

} // end namespace lst

#endif
