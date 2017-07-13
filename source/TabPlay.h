
#ifndef TABPLAY_H
#define TABPLAY_H

#include <vector>
#include <memory>
#include "LookupTableNew.hpp"
#include "Source.hpp"

class TabPlay: public Source {
    
public:
	TabPlay(LookupTableNew * table, bool repeat);
    
    void ResetHistory();
    //void SetPhase(double phase); // 0 to 1
    
    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
private:
    LookupTableNew * wavetable;
    std::size_t sampleIndex;
    std::vector<double> buffer;
    bool repeat;
};

#endif