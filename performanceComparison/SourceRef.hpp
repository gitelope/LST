
#ifndef SOURCEREF_HPP
#define SOURCEREF_HPP

#include <vector>
#include <memory>

// PrepareToPlay should
// 1. zero-out history (think IIR filters, delay lines, set currentTimeInSamples to -1).
// 2. set frame rate and resize output buffers if necessary
// 3. set sample rate (if appropriate)

//using SharedSourceRef = std::shared_ptr<class SourceRef>;

class SourceRef
{
public:

    virtual ~SourceRef(){};

    // returns a buffer of sound
    virtual std::vector<double> const & out(long long currentTimeInSamples) = 0;

    // use sampling rate and buffer size to initialize member state
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) = 0;
};

#endif
