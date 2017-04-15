
#ifndef Source2_hpp
#define Source2_hpp

#include <vector>
#include <memory>

// This may need revision:

// An object within PrepareToPlay should call PrepareToPlay on "internal" member instances, but not "external" *member* shared_ptrs

// PrepareToPlay should
// 1. zero-out history (think IIR filters, delay lines, set currentTimeInSamples to -1).
// 2. set frame rate and resize output buffers if necessary
// 3. set sample rate (if appropriate)

using SharedSource2 = std::shared_ptr<class Source2>;

class Source2
{
public:
    
    virtual ~Source2(){};
    
    // returns a buffer of sound
    virtual void Render(long long currentTimeInSamples) = 0;
    virtual std::vector<double> out() const = 0;
    // return children for the graph traverser
    // virtual std::vector<SharedSource2 &> children() = 0;
    // use sampling rate and buffer size to initialize member state
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) = 0;
};

#endif
