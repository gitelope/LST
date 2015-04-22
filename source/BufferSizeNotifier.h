
#ifndef __LST__BufferSizeNotifier__
#define __LST__BufferSizeNotifier__

#include <list>
#include <memory>
#include "BufferSizeObserver.h"

class BufferSizeNotifier{
public:
    explicit BufferSizeNotifier(std::size_t fpb);
    void SetFramesPerBuffer(std::size_t newFPB);
    void RegisterObserver(std::shared_ptr<BufferSizeObserver> &);
    std::size_t framesPerBuffer() const;
private:
    void NotifyObservers();
    std::list<std::weak_ptr<BufferSizeObserver>> observers;
    std::size_t fpb;
};


#endif
