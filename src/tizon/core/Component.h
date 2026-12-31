#pragma once
#include "ComponentTypeIDSystem.h"

class Entity; //forward declaration

class Component{
    public:
        //managing lifecycle of components
        enum class State {
            Uninitialized,
            Initializing,
            Active,
            Destroying,
            Destroyed
        };

    private:
        State state = State::Uninitialized;
        Entity* owner = nullptr;

    public:
        //virtual is used to achieve runtime polymorphism
        //Adding virtual tells the compiler to look at the actual OBJECT type at runtime instead.
        virtual ~Component();
        virtual void Initialize();

        bool IsActive() const {return state == State::Active; }
        void SetOwner(Entity* entity) { owner = entity; }
        Entity* GetOwner() const { return owner; }

        template<typename T>
        static std::size_t GetTypeID() {
            return ComponentTypeIDSystem::GetTypeID<T>();
        }

    protected:
        //OPTIONAL hooks because they are defined with empty bodies.
        virtual void OnInitialize() {}
        virtual void OnDestroy() {}
        virtual void Update(float deltaTime) {}
        virtual void Render() {}

        friend class Entity; //Allowing Entity to call protected methods

};