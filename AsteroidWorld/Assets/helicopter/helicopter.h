#pragma once

#include <string>
#include <unordered_map>

#include "components/simple_scene.h"
#include "components/transform.h"
#include "lab/tema/assets/marker/marker.h"

namespace lab
{
    class Helicopter 
    {
     public:
        Helicopter();
        ~Helicopter();

        void Init();
        void RotateProps(float deltaTimeSeconds);
        Mesh* CreateCube(glm::vec3 size, glm::vec3 color, std::string name);
        void RenderMesh(Shader* shader, gfxc::Camera* camera, Texture2D* texture, float deltaTime);
        void UpdatePos(float deltaTime, glm::vec3& targetPos);

        void SetPos(glm::vec3 pos);
        glm::vec3& GetPos();

        Marker* marker;

     private:
         float speed = 3.0f;
         float angle = 0;
         float height = 2.f;
         glm::vec3 currentPos = glm::vec3(0.f, 0.f, 0.f);
         glm::vec3 dir = glm::vec3(0);

         glm::vec3 bodyColor = glm::vec3(0.25f, 0.4f, 0.1f);
         glm::vec3 propColor = glm::vec3(0.3f, 0.3f, 0.3f);

         glm::vec3 bodySize = glm::vec3(2, 1, 1);
         glm::vec3 tailSize = glm::vec3(2, 0.5, 0.5);
         glm::vec3 bigBladeSize = glm::vec3(4, 0.05, 0.25);
         glm::vec3 smallBladeSize = glm::vec3(1, 0.15, 0.05);

         glm::mat4 bodyModel = glm::mat4(1);
         glm::mat4 tailModel = glm::mat4(1);
         glm::mat4 bigBlade1Model = glm::mat4(1);
         glm::mat4 bigBlade2Model = glm::mat4(1);
         glm::mat4 smallBlade1Model = glm::mat4(1);
         glm::mat4 smallBlade2Model = glm::mat4(1);

         Mesh* bodyMesh;
         Mesh* tailMesh;
         Mesh* bigBlade1Mesh;
         Mesh* bigBlade2Mesh;
         Mesh* smallBlade1Mesh;
         Mesh* smallBlade2Mesh;

    };
}   
