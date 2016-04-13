
#ifndef SOUNDSOURCE_H
#define SOUNDSOURCE_H

#include <vector>
#include <memory>

//ResetVisitedStatus() exists to handle upmixing with an implicit graph structure
//from whose root node we request sound. If a buffer has been rendered this tick,
//we do not re-compute.
//
//To reset the Source is to indicate that sound should be computed
//when the next client asks, but not for the subsequent requests until
//another reset. The first request every tick implicitly increments
//the phase of the Source. Consequently, without a request, phase will not
//be incremented which could be a limitation in some situations, like when
//outputs are being unplugged for a short time and then plugged back in.

//PrepareToPlay should
//1. zero-out history (think IIR filters, delay lines)
//2. set frame rate and resize output buffers if necessary
//3. set sample rate (if appropriate)
//4. reset visited status

using SharedSource = std::shared_ptr<class Source>;

class Source{
public:
    virtual ~Source()=0;
    virtual std::vector<double> const & out(unsigned long long int time)=0; //render a buffer of sound
    virtual void ResetVisitedStatus()=0; //reset before computing next buffer
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer)=0;
};

#endif
