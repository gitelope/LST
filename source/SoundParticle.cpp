
#include "SoundParticle.h"

SoundParticle::SoundParticle(Source & source)
:source(&source)
{
    mPosition = Vec3d(0.0);
    mVelocity = Vec3d(0.0);
    mAcceleration = Vec3d(0.0);
}
SoundParticle::SoundParticle(Source & source, Vec3d& position)
:source(&source)
{
    mPosition = position;
    mVelocity = Vec3d(0.0);
    mAcceleration = Vec3d(0.0);
}
SoundParticle::SoundParticle(Source & source, Vec3d& position, Vec3d& velocity)
:source(&source)
{
    mPosition = position;
    mVelocity = velocity;
    mAcceleration = Vec3d(0.0);
}
SoundParticle::SoundParticle(Source & source, Vec3d& position, Vec3d& velocity, Vec3d& acceleration)
:source(&source)
{
    mPosition = position;
    mVelocity = velocity;
    mAcceleration = acceleration;
}
std::vector<double> const & SoundParticle::out( unsigned long long int time ){
    return source->out(time);
}
const Vec3d SoundParticle::position() const {return mPosition;}
//uses Euler's method
void SoundParticle::UpdatePosition(double timeElapsed){
    mVelocity.Add(mAcceleration.product(timeElapsed));
    mPosition.Add(mVelocity.product(timeElapsed));
}
