
#ifndef LST_TabPlay_hpp
#define LST_TabPlay_hpp

#include <vector>
#include <memory>
#include "LookupTable.hpp"
#include "Source.hpp"

namespace lst
{

class TabPlay: public Source
{
public:

	TabPlay(LookupTable & table, bool repeat);
    
    void ResetHistory();
    //void SetPhase(double phase); // 0 to 1
    
    //Source
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:

    LookupTable & wavetable;
    std::size_t sampleIndex;
    std::vector<double> buffer;
    bool repeat;
};

} // namespace lst

#endif
