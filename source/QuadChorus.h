
#ifndef __LST__QuadChorus__
#define __LST__QuadChorus__

#include "Source.h"
#include "Mixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <vector>
#include "ChorusTap.h"
#include "Chorus.h"

using SharedQuadChorus = std::shared_ptr<class QuadChorus>;

class QuadChorus : public Source{
public:
    QuadChorus(double lowestFrequency);
    
    //Source interface
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source

    void RegisterInput(SharedSource & input);

    void SetMasterGain(double masterGain);
    void SetBaseDelay(double delay);
    void SetDepth(double depth);
    void SetRate(double frequency);
    void SetWetDryMix(double mix);
    //void Set(double gain, double delay, double depth, double frequency, double mix);
    void SetDelayLineLength(double seconds);

    void ResetHistory();
    
private:
    SharedChorus chorus;
    const int numTaps = 4; //this is quad chorus

    bool alreadyVisited;
    bool prepared;
    double sampleRate;

    std::vector<double> outputBuffer;
};

#endif
