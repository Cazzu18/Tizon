#include "Component.h"
#include "EventListener.h"
#include "CameraComponent.h"
#include "EventDispatcher.h"
#include "EventBus.h"
#include "TransformComponent.h"
#include "Events.h"
#include "Frustum.h"

#include <iostream>
#include <glm/glm.hpp>

//TODO: add appropriate header

//Camera Controller Component that LISTENS (Listener) for events
class CameraController : public Component, public EventListener {
    private:
        CameraComponent* camera;
        float moveSpeed = 5.0f;
        float rotateSpeed = 0.1f;

        bool moveForward = false;
        bool moveBackward = false;
        bool moveLeft = false;
        bool moveRight = false;
        bool moveUp = false;
        bool moveDown = false;

        float xOffset = 0.0f;
        float yOffset = 0.0f;
        bool zoom = false;

    public:
        void Initialize(){
            camera = GetOwner()->GetComponent<CameraComponent>();

            //Registering as event listener
            GetEventBus().AddListener(this);
        }

        void Update(float deltaTime) override {
            if(!camera) return;

            //handling movement
            glm::vec3 movement(0.0f);
            auto transform = GetOwner()->GetComponent<TransformComponent>();

            if(moveForward) movement.z -= 1.0f;
            if(moveBackward) movement.z += 1.0f;
            if(moveLeft) movement.x -= 1.0f;
            if(moveRight) movement.x += 1.0f;
            if(moveUp) movement.y += 1.0f; //TODO: verify if this is correct
            if(moveDown) movement.y -= 1.0f;

            //if magnitude(sqrt(x^2 + y^2 + z^2)) of the 3 dimensional vec > 0.0f which indicates movement
            if(glm::length(movement) > 0.0f){
                movement = glm::normalize(movement) * moveSpeed * deltaTime;

                if(transform){
                    glm::vec3 position = transform->GetPosition();
                    position += movement;
                    transform->SetPosition(position);
                }
            }

            if (xOffset != 0.0f || yOffset != 0.0f){
                xOffset *= rotateSpeed;
                yOffset *= rotateSpeed;

                if(transform){
                    glm::quat rotation = transform->GetRotation();

                    //Creating quaternions for pitch and yaw rotations
                    glm::quat pitchQuat = glm::angleAxis(glm::radians(yOffset), glm::vec3(1.0f, 0.0f, 0.0f)); //pitch around local X-axis
                    glm::quat yawQuat = glm::angleAxis(glm::radians(xOffset), glm::vec3(0.0f, 1.0f, 0.0f)); //yaw around local Y-axis

                    //Combining rotations (order matters)
                    rotation = yawQuat * rotation * pitchQuat; //applying yaw first then pitch

                    transform->SetRotation(rotation);
                }
            }

            if(zoom){
                if(yOffset > 0.0f){
                    camera->SetFieldOfView(camera->GetFieldOfView() - 1.0f); //zoom in
                } else if(yOffset < 0.0f){
                    camera->SetFieldOfView(camera->GetFieldOfView() + 1.0f); //zoom out
                }
            }
        }

        void OnEvent(const Event& event) override {
            EventDispatcher dispatcher(event);

            //Handling key press events
            dispatcher.Dispatch<KeyPressEvent>([this](const KeyPressEvent& e){
                switch(e.GetKeyCode()){
                    case KEY_W: moveForward = true; break;
                    case KEY_A: moveBackward = true; break;
                    case KEY_S: moveLeft = true; break;
                    case KEY_D: moveRight = true; break;
                    case KEY_SPACE: moveUp = true; break;
                    case KEY_LEFT_CONTROL: moveDown = true; break;
                }

                return false;
            });

            //Handline Key release events
            dispatcher.Dispatch<KeyReleaseEvent>([this](const KeyReleaseEvent& e){
                switch(e.GetKeyCode()){
                    case KEY_W: moveForward = false; break;
                    case KEY_A: moveBackward = false; break;
                    case KEY_S: moveLeft = false; break;
                    case KEY_D: moveRight = false; break;
                    case KEY_SPACE: moveUp = false; break;
                    case KEY_LEFT_CONTROL: moveDown = false; break;
                }

                return false;
            });

            //Handling window resize events
            dispatcher.Dispatch<WindowResizeEvent>([this](const WindowResizeEvent& e){
                if(camera){
                    float aspectRatio = static_cast<float>(e.GetWidth()) / static_cast<float>(e.GetHeight());
                    camera->SetAspectRatio(aspectRatio);
                }
                return false;
            });

            //Handling mouse movement events
            //TODO: might need to consider constraining pitch
            dispatcher.Dispatch<MouseMoveEvent>([this](const MouseMoveEvent& e){
                float xOff = static_cast<float>(e.GetXOffset());
                float yOff = static_cast<float>(e.GetYOffset());

                if(camera && (xOff != 0.0f || yOff != 0.0f)){
                    xOffset = xOff;
                    yOffset = yOff;
                }

                return false;
                //carry on
            });

            dispatcher.Dispatch<MouseScrollEvent>([this](const MouseScrollEvent& e){
                float yOff = static_cast<float>(e.GetYOffset());
                
                if(camera && yOff != 0.0f){
                    yOffset = yOff;
                    zoom = true;
                }

                return false;
            });
        }

        ~CameraController() override {
            //unregistering as even listener
            GetEventBus().RemoveListener(this);
        }

    private:
        EventBus& GetEventBus(){
            //TODO: Get event bus from somewhere (singleton or parameter)
            static EventBus eventBus;
            return eventBus;
        }

};

/*
 A camera entity should conceptually look like:
    
    auto* transform = cameraEntity.AddComponent<TransformComponent>();
    transform->SetPosition(initialPosition);

    auto* camera = cameraEntity.AddComponent<CameraComponent>();
    camera->SetPerspective(fov, aspectRatio, nearPlane, farPlane);

    cameraEntity.AddComponent<ThirdPersonCameraController>(targetEntity);
*/