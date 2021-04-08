
#ifndef LST_Delay_hpp
#define LST_Delay_hpp

#include "Source.hpp"
#include "LookupTable.hpp"

namespace lst
{

class Delay : public Source
{
public:

    Delay(double delayTime, Source & inputSignal, InterpolationStrategy is);
    void SetInput(Source & inputSignal);

    //Source
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void WriteSamples(std::vector<double> const & newSamples);
    void ResetHistory();

    double delayTime, sampleRate;
    std::size_t writeLocation; //location of write head in samples
    LookupTable table;
    std::vector<double> buffer; //not inititialized in the ctor
    Source * inputSignal;
};

} // namespace lst

#endif
