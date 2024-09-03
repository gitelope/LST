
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
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

    void SetInput (Source & newInput);

private:

    void WriteSamples (std::vector<double> const & input, size_t samplesRequested);
    void ResetHistory();

    double delayTime;
    double delayInSamples {0};
    size_t writeLocation {0};
    LookupTable table;
    Source * input;
    std::vector<Source *> children_ {input};
    std::vector<double> output;
};

} // namespace lst

#endif
