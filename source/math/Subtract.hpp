
#ifndef LST_Subtract_hpp
#define LST_Subtract_hpp

#include "../Source.hpp"

namespace lst
{

class Subtract :  public Source
{

public:

    Subtract(Source & A, Source & B);

    /* Source ABC */
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    /* end Source */
    
private:
    
    void ComputeDifference(std::vector<double> const & A,
                    std::vector<double> const & B);
    
    Source & sourceA;
    Source & sourceB;
    std::vector<double> buffer;
    double sampleRate;
};

} // namespace lst

#endif
