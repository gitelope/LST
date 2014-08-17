
#ifndef SOUNDSOURCE_H
#define SOUNDSOURCE_H

#include <vector>

class SoundSource{
public:
    virtual ~SoundSource(){};
	virtual std::vector<double> const & fillBuffer(int length)=0;
    virtual void ResetVisitedStatus()=0;
};

#endif
