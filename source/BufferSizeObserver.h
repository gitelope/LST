
#ifndef __LST__BufferSizeObserver__
#define __LST__BufferSizeObserver__

class BufferSizeNotifier;

class BufferSizeObserver{
public:
    virtual void SetFramesPerBuffer(double newFPB)=0;
    virtual ~BufferSizeObserver()=0;
};

#endif
