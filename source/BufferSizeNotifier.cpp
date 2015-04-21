
#include "BufferSizeNotifier.h"
#include "BufferSizeObserver.h"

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
            //pointer expired
        }
        
    }
}

void BufferSizeNotifier::RegisterObserver(std::shared_ptr<BufferSizeObserver> & observer){
    observers.push_back(observer);
}