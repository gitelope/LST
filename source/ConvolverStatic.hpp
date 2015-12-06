
#ifndef ConvolverStatic_hpp
#define ConvolverStatic_hpp

#include "Source.h"

class ConvolverStatic : public Source{
public:

    ConvolverStatic(std::vector<double> const & impulseResponse,
              SharedSource & signal);
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
private:
    std::vector<double> impulseResponse;
    SharedSource inputSignal;
    // needs output buffer and "overlap" buffer
    // (quotes are used on overlap because the output buffer
    // also overlaps.)
    std::vector<double> output;
    std::vector<double> extra;
    // use accumulating ring buffer for overlap region or a simple vector?
    // could a ring buffer class simplify usage?
    
    bool alreadyVisited = false;
    bool prepared = false;
    double sampleRate = 0;
};

#endif
