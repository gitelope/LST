
#ifndef LST_TabPlayExperimental_hpp
#define LST_TabPlayExperimental_hpp

#include <thread>
#include "LookupTable.hpp"
#include "Source.hpp"

// takes a start and stop time.
// when not running, phase does not advance
// and silence is output.

namespace lst
{

class TabPlayExperimental : public Source
{
public:
    
    TabPlayExperimental (LookupTable & table, double gain, bool repeat,
                        double startTimeInSeconds, double endTimeInSeconds);
    void ResetHistory();
    //void SetPhase(double phase); // 0 to 1
    
    //Source
    void Render (long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:

    LookupTable & wavetable;
    std::size_t sampleIndex;
	double gain;
    bool repeat;

    //no longer needed with new approach which separates out(lli) into Render(lli) and out().
    //std::mutex outMutex;
    
    // Outside of these times,
    // do not advance phase nor return anything but 0.
    double startTimeInSeconds, endTimeInSeconds;
    double sampleRate;

	std::vector<double> buffer; // output
};

} // namespace lst

#endif
