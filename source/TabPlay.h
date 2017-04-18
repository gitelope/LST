
#ifndef TABPLAY_H
#define TABPLAY_H

#include <vector>
#include <memory>
#include "SampleTable.h"
#include "Source.hpp"

using SharedTabPlay = std::shared_ptr<class TabPlay>;

class TabPlay: public Source {
    
public:
	TabPlay(SharedSampleTable & table, bool repeat);
    
    void ResetHistory();
    //void SetPhase(double phase); // 0 to 1
    
    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
private:
    SharedSampleTable wavetable;
    std::size_t sampleIndex;
    std::vector<double> buffer;
    bool repeat;
};

#endif