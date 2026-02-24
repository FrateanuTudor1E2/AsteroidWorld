#pragma once

#include <string>
#include <unordered_map>

#include "components/simple_scene.h"
#include "components/transform.h"


namespace lab
{
    class Tree 
    {
     public:
        Tree();
        ~Tree();

        void Init();
        Mesh* CreateCube(glm::vec3 size, glm::vec3 color, std::string name);
        void RenderMesh(Shader* shader, gfxc::Camera* camera, Texture2D* texture1, Texture2D* texture2, Texture2D* texture3, glm::mat4& segment, Mesh* mesh, GLfloat mix);
        void CreateTree(Shader* shader, gfxc::Camera* camera, float scale, glm::mat4 segment, int level,Texture2D* texture1, Texture2D* texture2,Texture2D* texture3);
        void CreateTreeAtPos(Shader* shader, gfxc::Camera* camera, glm::vec3 helipos, Texture2D* texture1, Texture2D* texture2, Texture2D* texture3);
        void SetPos(glm::vec3 pos);
        glm::vec3& GetPos();
        void SetId(float id);
        float getId();
        
     private:
     
         int treeLevels = 6;
         float id;
         float treeScale = 0.7;
         glm::vec3 heliPos;
         glm::vec3 position = glm::vec3(20.f, 0.5f, 20.f);
         glm::vec3 color = glm::vec3(0.5f, 1.0f, 0.2f);
  
         glm::vec3 segmentSize = glm::vec3(0.25f, 1, 0.25f);

         glm::mat4 segmentModel = glm::mat4(1);
 
         Mesh* segmentMesh;

     
    };
}   
