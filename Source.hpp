
#ifndef Source_hpp
#define Source_hpp

#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <memory>
#include <cassert>

// PrepareToPlay should
// 1. zero-out history (think IIR filters, delay lines, etc.)
// 2. set frame rate and resize output buffers if necessary
// 3. set sample rate (if appropriate)

using SharedSource = std::shared_ptr<class Source>;

class Source : public std::enable_shared_from_this<Source>
{
public:
    virtual ~Source();

    // renders a buffer of sound
    virtual void Render(long long currentTimeInSamples) = 0;
    // returns a buffer of sound
    virtual std::vector<double> out() const = 0;
    // use sampling rate and buffer size to initialize member state
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) = 0;
    // return children
    virtual std::vector<SharedSource> children() = 0;
    // get shared ptr (useful for acquiring shared_ptr to self if it exists)
    SharedSource getSharedPtr(); // for C++11 and 14, calling this before a shared_ptr to self exists results in UB. Be careful. 

    // implemented
    size_t AddSelfToScheduleAndReturnRank(std::vector<std::vector<SharedSource>> & schedule, std::unordered_set<SharedSource> & alreadyVisited, std::unordered_map<SharedSource,size_t> & alreadyRanked);
};

#endif
