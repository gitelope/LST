
#ifndef __LST__BufferSizeObserver__
#define __LST__BufferSizeObserver__

#include <cstdlib> //for std::size_t
class BufferSizeNotifier;

class BufferSizeObserver{
public:
    virtual void SetFramesPerBuffer(std::size_t newFPB)=0;
    virtual ~BufferSizeObserver()=0;
};

#endif
