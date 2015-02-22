
#ifndef VariableDelay_h
#define VariableDelay_h

//is this good for anything?

//class VariableDelay : public Source{
//public:
//	VariableDelay(Source & delay_time, int maxDelayInSamples, int frames_per_buffer, Source* input_signal)
//	: Source(frames_per_buffer){
//		delayBuffer = std::vector<float>(maxDelayInSamples);
//		writeLocation = 0;
//	}
//	std::vector<float> out(){
//		//should it read or write first?  maybe it depends where they are.
//
//		//increment
//		writeLocation += framesPerBuffer;
//		return buffer;
//	}
//	bool WriteSamples(std::vector<float> newSamples){
//		for(int i=0; i<newSamples.size(); i++){
//			delayBuffer[writeLocation] = newSamples[i];
//			writeLocation++; //increment by one? is this right?
//		}
//	}
//private:
//	int writeLocation; //location of write head in samples
//	float readLocation; //location of read head in seconds
//	std::vector<float> delayBuffer;
//};
//

#endif
