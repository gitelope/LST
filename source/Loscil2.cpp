
#include "Loscil2.h"

Loscil2::Loscil2(double vol,
                 std::shared_ptr<SoundSource> & freq,
                 double frameRate, int framesPerBuffer,
                 std::shared_ptr<LookupTable> & table)
:mTable(table),
mFreqSource(freq),
mBuffer(framesPerBuffer,0)
{
    volume = vol;
    mFrameRate = frameRate;
    phase = 0;
    mVisited=false;
}
std::vector<double> const & Loscil2::fillBuffer(size_t frames){
    if(!mVisited){
        LookupBuffer(mFreqSource->fillBuffer(frames));
        mVisited = true;
    }
    return mBuffer;
}
void Loscil2::ResetVisitedStatus(){
    if(mVisited){
        mFreqSource->ResetVisitedStatus();
        mVisited=false;
    }
}
char* Loscil2::getMessage(){return message;}  //get message

void Loscil2::LookupBuffer(std::vector<double> const & freq){
    for(size_t i=0; i<mBuffer.size(); i++){
        mBuffer.at(i)=mTable->amplitudeViaPhase(phase);
        frequency=freq.at(i);
        incrementPhaseASample();
    }
    //would it be better to increment phase all at once?
}

void Loscil2::incrementPhaseASample(){
    phaseIncrement = frequency/mFrameRate;
    phase += phaseIncrement;
    if(phase >= 1) phase--;
}
void Loscil2::incrementPhase(double increment){
    phase += increment;
    if(phase >= 1) phase--;
}