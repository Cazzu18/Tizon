// #pragma once
// #include <glm/glm.hpp> //linear algebra related types like vectors and matrices


// //TODO: Consolidate Camera and CameraComponent into CameraComponent for consistency.
// // enum class CameraMovement {
// //     FORWARD,
// //     BACKWARD,
// //     LEFT,
// //     RIGHT,
// //     UP,
// //     DOWN
// // }:

// class Camera {
// 	private:
// 		//Spatial positioning an orientation vectors
// 		//These form the camera's local coordinate system in world space
// 		glm::vec3 position; //cameras location in world coordinates
// 		glm::vec3 front; //Forward direction (where camera is looking)
// 		glm::vec3 up; //Camera's local up direction (for roll control)
// 		glm::vec3 right; //Cameras local right direction (perpendicular to front and up (cross product))
// 		glm::vec3 worldUp; //Global up vector reference (typically y-axis)

//         //Rotation representation using Euler angles
//         //Provides intuitve control while managing gimbal locks and other rotation complexities
//         float yaw; //Horizontal rotation around the world's up axis (left-right looking)
//         float pitch; //Vertical rotation around the camera's right axis (up-down looking)


//         //user interaction and behaviour parameters
//         //These control how the camera responds to input and environmental factors
//         float movementSpeed; //Units per second for transloaction movement
//         float mouseSensitivity; //Multiplier for mouse input to rotation angle conversion
//         float zoom; //Field of view control for perspective projection

//         //internal coordinate system maintenance
//         //We ensure mathematical consistency when orientation changes occur
//         void updateCameraVectors();

//     public:
//         //Constuctor with sensible defaults for common use cases
//         //provides flexibility while ensuring the camera starts in a predictable state
//         Camera(
//             glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), //we start at world origin
//             glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), //Y-axis as world up
//             float yaw = -90.0f, //Look along negative Z-axis (OpenGL convention)
//             float pitch = 0.0f //Level horizon
//         );

//         //Matrix generation for graphics integration
//         //These methods bridge between the camera's spatial representation and GPU requirements
//         glm::Mat4 getViewMatrix() const;
//         glm::mat4 getProjectionMatrix(float aspectRatio, float nearPlane = 0.1f, float farPlane = 100.0f) const;

//         //Input processing methods for different interaction modalities
//         //each method handles a specific type of user input with appropriate transformations
//         void processKeyboard(CameraMovement direction, float deltaTime); //keyboard based translation
//         void procesMouseMovement(float xOffset, float yOffset, bool constrainPitch = true); //mouse based rotation
//         void processMouseScroll(float yOffset); //zoom control via scroll wheel

//         //property access methods for external systems
//         //provides controlled access to internal state without exposing implementation details
//         /*
//             The getter methods provide controlled access to internal state, allowing external systems (like audio systems that need listener position, or culling systems that need view direction) to access camera properties without exposing the internal implementation details 
//             or allowing uncontrolled modification of the camera’s state.
//         */
//         glm::vec3 getPosition() const { return position; }
//         glm::vec3 getFront() const { return front; }
//         float getZoom() const { return zoom; }
// };