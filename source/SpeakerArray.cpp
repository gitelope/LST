
#include <cmath>
#include "SpeakerArray.h"

SpeakerArray::SpeakerArray(){}
SpeakerArray::SpeakerArray(std::string& type){
    if(type.compare("Pluriphonic")==0){
        const int numSpeakers = 8;
        const double offset = M_PI / numSpeakers;
        mRadius = 2.0; //meters.  I should measure this.
        double alpha = M_PI/4.0;
        
        //add speakers
        for(int i=0; i<numSpeakers; i++){
            mSpeakers.push_back
            (
                Vec3d(
                      mRadius*cos(offset+i*alpha),
                      0,
                      mRadius*sin(offset+i*alpha)
                      )
             );
        }
    }
    else if(type.compare("MBP")==0){
        mRadius = 0.159; //15.9 cm ~= 6.25 inches
        mSpeakers.push_back( Vec3d(-mRadius,0.0,0.0) );
        mSpeakers.push_back( Vec3d(mRadius,0.0,0.0) );
        //for two speakers, ring radius is half the speaker separation
    }
    else if(type.compare("headphones")==0){
        mRadius = 0.075;  //7.5cm ~= 3 inches
        mSpeakers.push_back( Vec3d(-mRadius,0.0,0.0) );
        mSpeakers.push_back( Vec3d(mRadius,0.0,0.0) );
        //for two speakers, ring radius is half the speaker separation
    }
}
const Vec3d SpeakerArray::position(std::size_t i) const{ return mSpeakers[i]; }
const double SpeakerArray::radius() const{ return mRadius; }
