
#ifndef LST_Source_hpp
#define LST_Source_hpp

#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <string>

namespace lst
{

class Source
{

public:

    virtual ~Source();

	// uniqueTaskNumber is used to allow the thread use any thread-specific data structures
	//
	// Say we have a ton of Sources whose output is summed together,
	// and we are rendering them using n asynchronous tasks, where n is
	// a relatively small number like hardware concurrency, we can save memory and perhaps time
	// by having them write not to an internal buffer but instead to an accumulating buffer
	// shared by all Source instances of the same derived class and then sum up those n buffers
	// rather than the many instance-specific buffers.
    virtual void Render(long long currentTimeInSamples, size_t uniqueTaskNumber) = 0;

	// PrepareToPlay should
	// 1. zero-out history (think IIR filters, delay lines, etc.)
	// 2. set buffer size and resize output buffers if necessary
	// 3. set sample rate (if appropriate)
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) = 0;

    virtual std::vector<double> out() const = 0;

	virtual std::vector<Source *> children() = 0;

    // Defined, but can be overriden.
	// Used for automated render scheduling by GraphManager.
    virtual size_t AddSelfToScheduleAndReturnRank(std::vector<std::vector<Source *>> & schedule, std::unordered_set<Source *> & alreadyVisited, std::unordered_map<Source *,size_t> & alreadyRanked);
};
    
} // namespace lst

#endif
