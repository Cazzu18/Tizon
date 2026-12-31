#pragma once
#include <iostream>
#include <vector>
#include "Entity.h"


/*
    Before rendering, we need to determine which object are visible to the camera. This is culling.
*/
class CameraComponent;
class BoundingBox;

class CullingSystem {
    private:
        CameraComponent* camera;
        std::vector<Entity*> visibleEntities;
        
    public:
        explicit CullingSystem(CameraComponent* cam) : camera(cam) {}

        void SetCamera(CameraComponent* cam){ camera = cam; }

        void CullScene(const std::vector<Entity*>& allEntities);

        const std::vector<Entity*>& GetVisibleEntities() const { return visibleEntities; }
};

