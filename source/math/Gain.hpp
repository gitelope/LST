
#ifndef LST_Gain_hpp
#define LST_Gain_hpp

#include "../Source.hpp"

namespace lst
{

class Gain : public Source
{
public:

    Gain (double gain, Source & input);
    
    // Source interface
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:
    
    Source & input;
    double gain;
    std::vector<double> buffer;
};

} // namespace lst

#endif
