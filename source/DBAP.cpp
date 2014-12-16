
#include "DBAP.h"

DBAP::DBAP(int channels, int framesPerBuffer, int samplingRate, std::string& type)
//: SoundSource(channels*framesPerBuffer)
{
    mBuffer = std::vector<double>(channels*framesPerBuffer,0);
    mChannels=channels; mFPB = framesPerBuffer; mSamplingRate=samplingRate;
    current_k = 0;
    rolloff = 6; //6dB -> inverse square attenuation
    n = rolloff/3.0;
    a = pow(10.0, - rolloff/20.0);
    spread = 0.08;
    speedOfSound = 170; // m/s
    //maybe play around with spread.
    //an algorithm for setting this is mentioned in the icmc2009 paper.
    
    //the buffer inherited from sound source is interlaced
    //it's size is therefore channels*framesPerBuffer
    currentDistances = std::vector<double>(channels);
    currentGains = std::vector<double>(channels);
    previousGains = std::vector<double>(channels);
    mSpeakerArray = SpeakerArray(type);
    soundParticles = std::list<SoundParticle*>();
    temporaryBuffer = std::vector<double>(mChannels);
    
}
int DBAP::channels() const { return mChannels; }
std::vector<double> const & DBAP::fillBuffer(size_t frames){
    ComputeBuffer();
    return mBuffer;
}
void DBAP::RegisterSoundParticle(SoundParticle& newParticle){
    soundParticles.push_back(&newParticle);
}
double DBAP::ringRadius(){ return mSpeakerArray.radius(); }

void DBAP::ComputeBuffer(){
    //zero out buffer
    for(size_t i=0; i < mBuffer.size(); i++){ mBuffer.at(i)=0; }
    //for every sound particle, compute weight of contribution to each speaker and add to the total
    std::list<SoundParticle*>::iterator currentParticle = soundParticles.begin();
    while(currentParticle != soundParticles.end()){
        
        //Vec3d pos = (**currentParticle).position();
        
        //currently polls particle position once per buffer
        //interpolate between the position at the start of each buffer and the position from the last buffer
        
        //no, what i should do is interpolate between the gains
        //how would i implement that?  That is, how do I have a frame rate that is not buffer rate?
        
        //std::cout << "\nparticle position: " << pos[0] << "," << pos[1] << "," << pos[2] << std::endl;
        //std::cout << "rolloff, n, a: " << rolloff << ", " << n << ", " << a << std::endl;
        
        //std::cout << "\nBefore computing distance: " << std::endl;
        //PrintDistancesKandGains();
        
        ComputeDistances(**currentParticle);
        
        //std::cout << "\nAfter computing distance and before computing k: " << std::endl;
        //PrintDistancesKandGains();
        
        current_k=computeK();
        
        //std::cout << "\nAfter computing k and before computing gains: " << std::endl;
        //PrintDistancesKandGains();
        
        ComputeGains();
        
        //std::cout << "\nAfter computing gains: " << std::endl;
        //PrintDistancesKandGains();
        
        RenderToInterlacedBuffer(**currentParticle);
        
        //std::cout << "FPB: " << mFPB << "  samplingRate: " << mSamplingRate
        //    << "FPB/samplingRate: " << (double)mFPB/mSamplingRate << std::endl;
        (**currentParticle).UpdatePosition((double)mFPB/mSamplingRate);
        
        currentParticle++; //Can I consolidate this?
        //previousGains=currentGains;
    }
}
void DBAP::PrintDistancesKandGains() const{
    PrintSpeakerDistances(); PrintK(); PrintSpeakerGains();
}
void DBAP::PrintK() const{
    std::cout << "k: " << current_k << std::endl;
}
void DBAP::PrintSpeakerDistances() const{
    std::cout << "speaker distances: ";
    for(int i=0; i<mChannels; i++){
        std::cout << currentDistances.at(i) << " ";
    }
    std::cout << std::endl;
}
void DBAP::PrintSpeakerGains() const{
    std::cout << "speaker gains: ";
    for(int i=0; i<mChannels; i++){
        std::cout << currentGains.at(i) << " ";
    }
    std::cout << std::endl;
}
void DBAP::RenderToInterlacedBuffer(SoundParticle& particle){
    temporaryBuffer = particle.fillBuffer(mFPB);
    for(size_t sample = 0; sample < temporaryBuffer.size(); sample++){
        for(int channel = 0; channel < mChannels; channel++){
            mBuffer[sample*mChannels + channel] += (temporaryBuffer.at(sample)*currentGains.at(channel));
        }
    }
}
double DBAP::computeK() const{
    double sum = 0;
    for(int i=0; i<mChannels; i++){
        sum += pow(1.0/currentDistances.at(i),2.0);
    }
    return 2*a/sqrt(sum);
}
void DBAP::ComputeGains(){
    for(int i = 0; i < mChannels; i++){
        currentGains[i] = current_k/(2.0*currentDistances.at(i)*a);
    }
}
double DBAP::distanceWithSpread(Vec3d sourcePos, Vec3d speakerPos){
    return sqrt( (sourcePos.difference(speakerPos)).magSquared() + pow(spread,2.0) );
}
void DBAP::ComputeDistances(SoundParticle& currentParticle){
    for(int i = 0; i < mChannels; i++){
        currentDistances.at(i) = distanceWithSpread(currentParticle.position(),mSpeakerArray.position(i));
    }
}
