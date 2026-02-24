#include "lab/tema/tema.h"
#include "lab/tema/assets/tree/tree.h"
#include <vector>
#include <string>
#include <iostream>
#include <stb/stb_image.h>

using namespace std;
using namespace lab;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Tree::Tree()
{
}


Tree::~Tree()
{
}


void Tree::Init() 
{ 
    segmentModel = glm::mat4(1);
    segmentMesh = CreateCube(segmentSize, color, "segment");
    
}


Mesh* Tree::CreateCube(glm::vec3 size, glm::vec3 color, std::string name)
{
    vector<VertexFormat> vertices
    {
        VertexFormat(glm::vec3(-0.5, -0.5, 0.5) * size, color,glm::vec3(0),glm::vec2(0,0)),
        VertexFormat(glm::vec3(0.5, -0.5, 0.5) * size, color,glm::vec3(0),glm::vec2(1,0)),
        VertexFormat(glm::vec3(-0.5, 0.5, 0.5) * size, color,glm::vec3(0),glm::vec2(1,1)),
        VertexFormat(glm::vec3(0.5, 0.5, 0.5) * size, color,glm::vec3(0),glm::vec2(0,1)),
        VertexFormat(glm::vec3(-0.5, -0.5, -0.5) * size, color,glm::vec3(0),glm::vec2(0,0)),
        VertexFormat(glm::vec3(0.5, -0.5, -0.5) * size, color,glm::vec3(0),glm::vec2(1,0)),
        VertexFormat(glm::vec3(-0.5, 0.5, -0.5) * size, color,glm::vec3(0),glm::vec2(1,1)),
        VertexFormat(glm::vec3(0.5, 0.5, -0.5) * size, color,glm::vec3(0),glm::vec2(0,1)),
    };
    vector<unsigned int> indices
    {
        0, 1, 2,    // indices for first triangle
        1, 3, 2,    // indices for second triangle
        2, 3, 7,
        2, 7, 6,
        1, 7, 3,
        1, 5, 7,
        6, 7, 4,
        7, 5, 4,
        0, 4, 1,
        1, 4, 5,
        2, 6, 4,
        0, 2, 4
    };
    Mesh* cube = new Mesh(name);
    cube->InitFromData(vertices, indices);
    return cube;
}

void lab::Tree::RenderMesh(Shader* shader, gfxc::Camera* camera, Texture2D* texture1, Texture2D* texture2, Texture2D* texture3, glm::mat4 &segment, Mesh* mesh, GLfloat mix)
{
    if (!shader || !shader->GetProgramID())
        return;

    // Render an object using the specified shader and the specified position
    glUseProgram(shader->program);

    // Bind view matrix
    glm::mat4 viewMatrix = camera->GetViewMatrix();
    int loc_view_matrix = glGetUniformLocation(shader->program, "View");
    glUniformMatrix4fv(loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // Bind projection matrix
    glm::mat4 projectionMatrix = camera->GetProjectionMatrix();
    int loc_projection_matrix = glGetUniformLocation(shader->program, "Projection");
    glUniformMatrix4fv(loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    glUniform1f(glGetUniformLocation(shader->program, "mixfactor"), mix);
    glUniform3fv(glGetUniformLocation(shader->program, "helipos"), 1,glm::value_ptr(heliPos));
    glUniform1f(glGetUniformLocation(shader->program, "id"), id);

    if (texture1)
    {

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 0);
    }
    if (texture2)
    {

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_2"), 1);
    }
    if (texture3)
    {

        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, texture3->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_3"), 2);
    }

    {
        GLint loc_modelBody_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelBody_matrix, 1, GL_FALSE, glm::value_ptr(segment));


        glBindVertexArray(mesh->GetBuffers()->m_VAO);
        glDrawElements(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
  
}

void lab::Tree::CreateTree(Shader* shader,gfxc::Camera* camera, float scale, glm::mat4 segment, int level, Texture2D* texture1, Texture2D* texture2, Texture2D* texture3)
{
    if(level<=0)
    {
        return;
    }

    GLfloat mix = 0.f;

    if (level == 1)
    {
        mix = 1;
    }
    if (level == 2)
    {
        mix = 0.5;
    }

    RenderMesh(shader, camera, texture1, texture2, texture3, segment, segmentMesh, mix);

    glm::mat4 nextSegment = glm::translate(segment, glm::vec3(0, 0.5, 0));
    nextSegment = glm::scale(nextSegment, glm::vec3(scale));
   
    for (int i = 0; i < 3; i++)
    {
        float angle = glm::radians(120.0f * i);
        glm::mat4 segMatrix = glm::rotate(nextSegment, angle, glm::vec3(0, 1, 0));

        segMatrix = glm::translate(segMatrix, glm::vec3(0, -scale, 0));
        segMatrix = glm::rotate(segMatrix, glm::radians(45.0f), glm::vec3(1, 0, 0));
        segMatrix = glm::translate(segMatrix, glm::vec3(0, scale, 0));
        CreateTree(shader, camera, scale, segMatrix, level - 1, texture1, texture2, texture3);
    }
}

void lab::Tree::CreateTreeAtPos( Shader* shader, gfxc::Camera* camera,glm::vec3 helipos ,Texture2D* texture1, Texture2D* texture2, Texture2D* texture3)
{
    heliPos = helipos;
    glm::mat4 positionMatrix = glm::translate(glm::mat4(1), position);
    CreateTree(shader, camera, treeScale, positionMatrix,treeLevels, texture1, texture2, texture3);
}

void lab::Tree::SetPos(glm::vec3 pos)
{
    position = pos;
}

glm::vec3& lab::Tree::GetPos()
{
    return position;
}

void lab::Tree::SetId(float id)
{
    this->id = id;
}

float lab::Tree::getId()
{
    return id;
}








