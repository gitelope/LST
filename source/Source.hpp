
#ifndef LST_Source_hpp
#define LST_Source_hpp

#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <string>

// PrepareToPlay should
// 1. zero-out history (think IIR filters, delay lines, etc.)
// 2. set frame rate and resize output buffers if necessary
// 3. set sample rate (if appropriate)

namespace lst
{

class Source
{

public:

    virtual ~Source();

    virtual void Render(long long currentTimeInSamples) = 0;
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) = 0;
    virtual std::vector<double> out() const = 0;
    virtual std::vector<Source *> children() = 0;

    // defined, but can be overriden
    virtual size_t AddSelfToScheduleAndReturnRank(std::vector<std::vector<Source *>> & schedule, std::unordered_set<Source *> & alreadyVisited, std::unordered_map<Source *,size_t> & alreadyRanked);
};
    
} // namespace lst

#endif
