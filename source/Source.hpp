
#ifndef LST_Source_hpp
#define LST_Source_hpp

#include <vector>
#include <unordered_set>
#include <unordered_map>

// PrepareToPlay should
// 1. zero-out history (think IIR filters, delay lines, etc.)
// 2. set frame rate and resize output buffers if necessary
// 3. set sample rate (if appropriate)

namespace lst {

class Source {
public:
    virtual ~Source(); // implemented
    // renders a buffer of sound
    virtual void Render(long long currentTimeInSamples) = 0;
    // use sampling rate and buffer size to initialize member state
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) = 0;
    // returns a buffer of sound
    virtual std::vector<double> out() const = 0;
    // return children
    virtual std::vector<Source *> children() = 0;

    // non-virtual
    // throws GraphCycleException
    size_t AddSelfToScheduleAndReturnRank(std::vector<std::vector<Source *>> & schedule, std::unordered_set<Source *> & alreadyVisited, std::unordered_map<Source *,size_t> & alreadyRanked);
};

class GraphCycleException : public std::exception
{
public:
    const char * what() const noexcept
    {
        return "Cycle detected in the audio graph.";
    }
};
    
} // namespace lst

#endif
