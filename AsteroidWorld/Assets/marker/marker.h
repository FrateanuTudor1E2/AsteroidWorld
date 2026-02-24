#pragma once

#include <string>
#include <unordered_map>

#include "components/simple_scene.h"
#include "components/transform.h"


namespace lab
{
    class Marker 
    {
     public:
        Marker();
        ~Marker();

        void Init();
        void Oscillate(float deltaTimeSeconds);
        Mesh* CreateCube(glm::vec3 size, glm::vec3 color, std::string name);
        Mesh* CreateCircle(float raza, glm::vec3 color, std::string name);
        void RenderMesh(Shader* shader, gfxc::Camera* camera, Texture2D* texture,glm::vec3 helipos ,float deltaTime);
  
        void SetPos(glm::vec3 pos);
        glm::vec3& GetPos();

        bool active = false;

     private:
     
         

         glm::vec3 position = glm::vec3(0.f, 0.f, 0.f);
         glm::vec3 color = glm::vec3(0.5f, 1.0f, 0.2f);
  
         glm::vec3 cylinderSize = glm::vec3(0.5f, 2, 0.5f);
         glm::vec3 circleSize = glm::vec3(1, 0, 1);

         glm::mat4 cylinderModel = glm::mat4(1);
         glm::mat4 circleModel = glm::mat4(1);
   
         Mesh* cylinderMesh;
         Mesh* circleMesh;
     
    };
}   
