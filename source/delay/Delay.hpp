
#ifndef LST_Delay_hpp
#define LST_Delay_hpp

#include "../Source.hpp"
#include "../sampling/LookupTable.hpp"

#include <vector>

namespace lst
{

class Delay : public Source
{
public:

    Delay (double delayTime, Source & input, InterpolationStrategy is);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

    void SetInput (Source & newInput);

private:

    void WriteSamples (Buffer const & inputBuffer, int samplesRequested);
    void ResetHistory();

    double delayTime;
    double delayInSamples {0};
    int writeLocation {0};
    LookupTable table;
    Source * input;
    std::vector<Source *> children_ {input};
    Buffer output;
};

} // namespace lst

#endif
