
#include "SoundParticle.h"

SoundParticle::SoundParticle(SoundSource& soundSource){
    mSoundSource = &soundSource;
    mPosition = Vec3d(0.0);
    mVelocity = Vec3d(0.0);
    mAcceleration = Vec3d(0.0);
}
SoundParticle::SoundParticle(SoundSource & soundSource, Vec3d& position){
    mSoundSource = &soundSource;
    mPosition = position;
    mVelocity = Vec3d(0.0);
    mAcceleration = Vec3d(0.0);
}
SoundParticle::SoundParticle(SoundSource & soundSource, Vec3d& position, Vec3d& velocity){
    mSoundSource = &soundSource;
    mPosition = position;
    mVelocity = velocity;
    mAcceleration = Vec3d(0.0);
}
SoundParticle::SoundParticle(SoundSource & soundSource, Vec3d& position, Vec3d& velocity, Vec3d& acceleration){
    mSoundSource = &soundSource;
    mPosition = position;
    mVelocity = velocity;
    mAcceleration = acceleration;
}
std::vector<double> const & SoundParticle::fillBuffer(size_t frames){
    return mSoundSource->fillBuffer(frames);
}
const Vec3d SoundParticle::position() const {return mPosition;}
//uses Euler's method
void SoundParticle::UpdatePosition(double timeElapsed){
    mVelocity.Add(mAcceleration.product(timeElapsed));
    mPosition.Add(mVelocity.product(timeElapsed));
}
