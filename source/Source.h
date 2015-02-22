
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

class Source{
public:
    virtual ~Source()=0;
    virtual std::vector<double> const & out()=0; //render a buffer of sound
    virtual void ResetVisitedStatus()=0; //reset before computing next buffer
};

using SharedSource = std::shared_ptr<Source>;

#endif
