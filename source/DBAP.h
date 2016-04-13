#ifndef DBAP_H
#define DBAP_H

#include <string>
#include <vector>
#include <list>
#include "Vec.h"
#include "SoundParticle.h"
#include "SpeakerArray.h"

//measure Pluriphonic radius

//may need to add in interpolation since gain is computed at block rate

//try manipulating the speed of sound.  That should be fun.  Could create uniform speed fields.
//the time for a delay line would depend on the sound's path through these blocks of varied speed.
//Might create very interesting effects

//DBEP

//drag. linear and quadratic.
//braking, accelerating.

//decorate SpeakerArray with Listener attached to the center who can rotate and translate position (move)

//moving source, moving listener
class DBAP : public Source{
	
public:
    DBAP(SpeakerArray const & speakerArray, std::size_t framesPerBuffer, int samplingRate);
	std::vector<double> const & out(unsigned long long int time) override;
	void RegisterSoundParticle(SoundParticle& newParticle);
    double ringRadius();
    
	
private:

    std::size_t channels() const;
	void ComputeBuffer(unsigned long long int time);
	void PrintDistancesKandGains() const;
	void PrintK() const;
	void PrintSpeakerDistances() const;
	void PrintSpeakerGains() const;
	void RenderToInterlacedBuffer(SoundParticle& particle, unsigned long long int time);
	double computeK() const;
	void ComputeGains();
	double distanceWithSpread(Vec3d sourcePos, Vec3d speakerPos);
	void ComputeDistances(SoundParticle& currentParticle);
	
	double rolloff,n,a; //Chowning uses inverse square for near-field and inverse far-field
	double spread,speedOfSound; 
	//int mChannels;
    int mSamplingRate;
	SpeakerArray mSpeakerArray;
	std::list<SoundParticle*> soundParticles;
	std::vector<double> currentDistances; 
	std::vector<double> currentGains;
    std::vector<double> previousGains;
	double current_k;
	std::vector<double> temporaryBuffer;
    std::size_t mFPB;
    std::vector<double> buffer;
	
};

#endif