
#include "Loscil2.h"

Loscil2::Loscil2(double vol, SoundSource & freq, double frameRate, int framesPerBuffer, LookupTable & table){
    mBuffer = std::vector<double>(framesPerBuffer,0);
    volume = vol;
    mFreqSource = &freq;
    mFrameRate = frameRate;
    mTable = &table;
    //tableSize = sineTable->size();
    phase = 0;
    mVisited=false;
}
std::vector<double> const & Loscil2::fillBuffer(int frames){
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

void Loscil2::LookupBuffer(std::vector<double> freq){
    for(int i=0; i<mBuffer.size(); i++){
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