
#ifndef WaveformGenerator_h
#define WaveformGenerator_h

#include <cmath>
#include <vector>
#include <memory>
#include "WritableTable.h"


class WaveformGenerator{
public:
    enum class Shapes{SINE, COSINE};
    static void Generate(Shapes shape, std::shared_ptr<WritableTable> & buffer){
        switch (shape) {
            case Shapes::SINE:
                GenerateSineTable(buffer); break;
            case Shapes::COSINE:
                GenerateCosineTable(buffer); break;
            default:
                break;
        }
    }
private:
    static void GenerateCosineTable(std::shared_ptr<WritableTable> & buffer){
        
        const std::size_t length = buffer->length();
        const double lengthDoublePrecision = length;
        
        for(std::size_t frame=0; frame<length; frame++ ){
            const double phase = frame/lengthDoublePrecision;
            buffer->WriteSample(frame, cos(2.*M_PI * phase));
        }
    }
    static void GenerateSineTable(std::shared_ptr<WritableTable> & buffer){
        
        const std::size_t length = buffer->length();
        const double lengthDoublePrecision = length;
        
        for(std::size_t frame=0; frame<length; frame++){
            const double phase = frame/lengthDoublePrecision;
            buffer->WriteSample(frame, sin(2.*M_PI * phase));
        }
    }
    
};

#endif
