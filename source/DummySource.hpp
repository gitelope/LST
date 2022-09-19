
#ifndef LST_DummySource_hpp
#define LST_DummySource_hpp

#include "Source.hpp"

namespace lst
{

    /// To be used as a place holder for setting up a dummy input at construction time in a feedback scenario. If user does not replace with a 'legit' input, exception will be thrown when methods of the Source interface are called.

class DummySource : public lst::Source
{

public:
    
    void Render (long long currentTimeInSamples, size_t samplesRequested);
    void PrepareToPlay (double frameRate, std::size_t framesPerBuffer);
    std::vector<double> out() const;
    std::vector<Source *> children();
    
    size_t AddSelfToScheduleAndReturnRank (std::vector<std::vector<Source *>> & schedule, std::unordered_set<Source *> & alreadyVisited, std::unordered_map<Source *,size_t> & alreadyRanked);
    
private:

    const std::string errorMessage = "DummySource should have been replaced with a real source.";
};


} // namespace lst

#endif
