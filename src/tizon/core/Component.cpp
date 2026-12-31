#include "Component.h"
#include "ComponentTypeIDSystem.h"
#include <cstddef>

//virtual is used to achieve runtime polymorphism
//Adding virtual tells the compiler to look at the actual OBJECT type at runtime instead.
Component::~Component(){
    if(state != State::Destroyed){
        state = State::Destroying;
        OnDestroy();
        state = State::Destroyed;
    }
} //virtual destructors. Any class with virtual functions must have a virtual destructor

void Component::Initialize() {
    if(state == State::Uninitialized){
        state = State::Initializing;
        OnInitialize();
        state = State::Active;
    }
}