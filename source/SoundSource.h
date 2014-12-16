
#ifndef SOUNDSOURCE_H
#define SOUNDSOURCE_H

#include <vector>

class SoundSource{
public:
    virtual ~SoundSource()=0;
	virtual std::vector<double> const & fillBuffer(size_t length)=0;
    virtual void ResetVisitedStatus()=0;
};

#endif
