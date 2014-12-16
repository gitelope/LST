#ifndef SOUNDPARTICLE_H
#define SOUNDPARTICLE_H

//a grouping of a sound source and a particle existing in 3-D space
//the particle is used to spatialize the sound source

//would it make most sense to give a sound "bouncer" one 3-D particle for position
//and another N-D particle for SFX.  I think so.  That way, the particle's spatial position
//follows that of a particle moving in 3-D which is what we are used to.
//Putting everything all together is fine also.
//The former way sort of groups reasonable groupings in a way that results in energy conservation
//among groupings.

#include <vector>
#include "Vec.h"
#include "SoundSource.h"

class SoundParticle{
public:
	
    SoundParticle(SoundSource& soundSource);
	SoundParticle(SoundSource & soundSource, Vec3d& position);
    SoundParticle(SoundSource & soundSource, Vec3d& position, Vec3d& velocity);
	SoundParticle(SoundSource & soundSource, Vec3d& position, Vec3d& velocity, Vec3d& acceleration);
	std::vector<double> const & fillBuffer(size_t frames);
    const Vec3d position() const;
	
    //uses Euler's method
	void UpdatePosition(double timeElapsed);
	
private:
	SoundSource* mSoundSource;
	Vec3d mPosition, mVelocity, mAcceleration;
};

#endif