#include "CullingSystem.h"
#include "MeshComponent.h"
#include "TransformComponent.h"
#include "CameraComponent.h" //create or us cameracomponent.h
#include "BoundingBox.h"
#include "Frustum.h"

#include <iostream>
#include <vector>


void CullingSystem::CullScene(const std::vector<Entity*>& allEntities){
    visibleEntities.clear();

    if(!camera) return;

    //Get camera frustum
    Frustum frustum = camera->GetFrustum();

    //Checking each entity against the frustum
    for(auto entity: allEntities){
        if(!entity->IsActive()) continue;

        auto meshComponent = entity->GetComponent<MeshComponent>();
        if(!meshComponent) continue;

        auto transformComponent = entity->GetComponent<TransformComponent>();
        if(!transformComponent) continue;

        //Get bounding box of the mesh
        BoundingBox boundingBox = meshComponent->GetBoundingBox();

        //Transform bounding box by entity transform
        boundingBox.Transform(transformComponent->GetTransformMatrix());

        //checking if bounding box is visible
        if(frustum.Intersect(boundingBox)){
            visibleEntities.push_back(entity);
        }
    }
}

