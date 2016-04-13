
#include "DBAP.h"

DBAP::DBAP(SpeakerArray const & speakerArray, std::size_t framesPerBuffer, int samplingRate)
:mSpeakerArray(speakerArray),
//channels() returns # of speakers in array
currentDistances(channels()),
currentGains(channels()),
previousGains(channels()),
temporaryBuffer(channels()),
buffer(channels() * framesPerBuffer)
{
    mFPB = framesPerBuffer;
    mSamplingRate=samplingRate;
    current_k = 0;
    rolloff = 6; //6dB -> inverse square attenuation
    n = rolloff/3.0;
    a = pow(10.0, - rolloff/20.0);
    spread = 0.08;
    speedOfSound = 340; // m/s
    //maybe play around with spread.
    //an algorithm for setting this is mentioned in the icmc2009 paper.
    
    //soundParticles = std::list<SoundParticle*>();
}
//int DBAP::channels() const { return mChannels; }
std::vector<double> const & DBAP::out( unsigned long long int time ){
    ComputeBuffer(time);
    return buffer;
}
void DBAP::RegisterSoundParticle(SoundParticle& newParticle){
    soundParticles.push_back(&newParticle);
}
double DBAP::ringRadius(){ return mSpeakerArray.radius(); }

void DBAP::ComputeBuffer(unsigned long long int time){
    
    //zero out buffer
    for(auto & eachSample : buffer){ eachSample=0; }
    
    //for every sound particle, compute weight of contribution to each speaker and add to the total
    for(SoundParticle * currentParticle : soundParticles){
        
        //Vec3d pos = (**currentParticle).position();
        
        //currently polls particle position once per buffer
        //interpolate between the position at the start of each buffer and the position from the last buffer
        
        //no, what i should do is interpolate between the gains
        //how would i implement that?  That is, how do I have a frame rate that is not buffer rate?
        
        //std::cout << "\nparticle position: " << pos[0] << "," << pos[1] << "," << pos[2] << std::endl;
        //std::cout << "rolloff, n, a: " << rolloff << ", " << n << ", " << a << std::endl;
        
        //std::cout << "\nBefore computing distance: " << std::endl;
        //PrintDistancesKandGains();
        
        ComputeDistances(*currentParticle);
        
        //std::cout << "\nAfter computing distance and before computing k: " << std::endl;
        //PrintDistancesKandGains();
        
        current_k=computeK();
        
        //std::cout << "\nAfter computing k and before computing gains: " << std::endl;
        //PrintDistancesKandGains();
        
        ComputeGains();
        
        //std::cout << "\nAfter computing gains: " << std::endl;
        //PrintDistancesKandGains();
        
        RenderToInterlacedBuffer(*currentParticle, time);
        
        currentParticle->UpdatePosition((double)mFPB/mSamplingRate);
        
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
    for(auto const & eachDistance : currentDistances){
        std::cout << eachDistance << " ";
    }
    std::cout << std::endl;
}
void DBAP::PrintSpeakerGains() const{
    std::cout << "speaker gains: ";
    for(auto const &  eachGain : currentGains){
        std::cout << eachGain << " ";
    }
    std::cout << std::endl;
}
void DBAP::RenderToInterlacedBuffer(SoundParticle & particle,
                                    unsigned long long int time){
    
    temporaryBuffer = particle.out( time );
    for(std::size_t sample = 0; sample < temporaryBuffer.size(); sample++){
        for(std::size_t channel = 0; channel < channels(); channel++){
            buffer[sample*channels() + channel]
            += (temporaryBuffer.at(sample)*currentGains.at(channel));
        }
    }
}
double DBAP::computeK() const{
    double sum = 0;
    for(std::size_t i=0; i<channels(); i++){
        sum += pow(1.0/currentDistances.at(i),2.0);
    }
    return 2*a/sqrt(sum);
}
void DBAP::ComputeGains(){
    for(std::size_t i = 0; i < channels(); i++){
        currentGains[i] = current_k/(2.0*currentDistances.at(i)*a);
    }
}
double DBAP::distanceWithSpread(Vec3d sourcePos, Vec3d speakerPos){
    return sqrt( (sourcePos.difference(speakerPos)).magSquared() + pow(spread,2.0) );
}
void DBAP::ComputeDistances(SoundParticle& currentParticle){
    for(std::size_t i = 0; i < channels(); i++){
        currentDistances.at(i) = distanceWithSpread(currentParticle.position(),mSpeakerArray.position(i));
    }
}
std::size_t DBAP::channels() const{
    return mSpeakerArray.numberOfSpeakers();
}
