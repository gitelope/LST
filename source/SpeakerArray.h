#ifndef SPEAKERARRAY_H
#define SPEAKERARRAY_H

#include <string>
#include <vector>
#include "Vec.h"

class SpeakerArray{
public:
    
	SpeakerArray();
	SpeakerArray(std::string& type);
	const Vec3d position(int i) const;
    const double radius() const;
    const std::size_t numberOfSpeakers() const;
	
private:
    
	std::vector<Vec3d> mSpeakers;
    double mRadius;
    
};

#endif