
#ifndef LST_Source_hpp
#define LST_Source_hpp

#include <LST/Buffer.hpp>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>

namespace lst
{

class Source
{

public:

    virtual ~Source();

    virtual void Render (long long currentTimeInSamples, int samplesRequested) = 0;

    // PrepareToPlay should
    // 1. zero-out history (think IIR filters, delay lines, etc.)
    // 2. set buffer size and resize output buffers if necessary
    // 3. set sample rate (if appropriate)
    virtual void PrepareToPlay (double frameRate, int framesPerBuffer) = 0;

    virtual Buffer const & out() const = 0;

    virtual std::vector<Source *> const & children() = 0;

    // Defined, but can be overriden.
    // Used for automated render scheduling by GraphManager.
    virtual size_t AddSelfToScheduleAndReturnRank (std::vector<std::vector<Source *>> & schedule,
                                                   std::unordered_set<Source *> & alreadyVisited,
                                                   std::unordered_map<Source *,size_t> & alreadyRanked);
};

} // namespace lst

#endif
