
#ifndef SOURCE_H
#define SOURCE_H

#include <vector>
#include <memory>

// PrepareToPlay should
// 1. zero-out history (think IIR filters, delay lines, set currentTimeInSamples to -1).
//
// 2. set frame rate and resize output buffers if necessary
// 3. set sample rate (if appropriate)

using SharedSource = std::shared_ptr<class Source>;

class Source
{
public:

    virtual ~Source(){};

    // returns a buffer of sound
    virtual std::vector<double> out(long long currentTimeInSamples) = 0;

    // use sampling rate and buffer size to initialize member state
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) = 0;
};

#endif
