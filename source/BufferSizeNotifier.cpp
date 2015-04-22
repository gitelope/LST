
#include "BufferSizeNotifier.h"
#include "BufferSizeObserver.h"
#include <iostream>

BufferSizeNotifier::BufferSizeNotifier(std::size_t fpb)
:fpb(fpb)
{}

void BufferSizeNotifier::SetFramesPerBuffer(std::size_t newFPB)
{
    if(fpb!=newFPB){
        fpb=newFPB;
        NotifyObservers();
    }
}

void BufferSizeNotifier::NotifyObservers()
{
    for(auto & observer : observers)
    {
        if (auto temp = observer.lock()) {
            // Has to be copied into a shared_ptr before usage
            temp->SetFramesPerBuffer(fpb);
        }
        else {
            //pointer expired.
            //figure out how to remove it.
        }
        
    }
}

void BufferSizeNotifier::RegisterObserver(std::shared_ptr<BufferSizeObserver> & observer){
    observer->SetFramesPerBuffer(fpb);
    observers.push_back(observer);
}

std::size_t BufferSizeNotifier::framesPerBuffer() const{
    return fpb;
}
