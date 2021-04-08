
#ifndef LST_Add_hpp
#define LST_Add_hpp

#include "Source.hpp"

namespace lst
{

class Add :  public Source
{

public:

    Add(Source & A, Source & B);
    void SetInputs(Source & A, Source & B);

    /* Source interface */
	void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    /* end Source */

private:
	
    void ComputeSum(std::vector<double> const & A,
             std::vector<double> const & B);

    Source * sourceA;
    Source * sourceB;
    std::vector<double> buffer;
};
    
} // namespace lst

#endif
