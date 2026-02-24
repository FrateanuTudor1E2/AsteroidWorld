#include "lab/tema/tema.h"
#include "lab/tema/assets/helicopter/helicopter.h"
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


Helicopter::Helicopter()
{
}


Helicopter::~Helicopter()
{
}


void Helicopter::Init() 
{

    bodyMesh = CreateCube(bodySize, bodyColor,"body");
    bodyModel = glm::translate(bodyModel, glm::vec3(0.5f, 0.5f, 0));
    bodyModel = glm::scale(bodyModel, glm::vec3(0.5f));

    bigBlade1Mesh = CreateCube(bigBladeSize, propColor,"bigBlade");
    bigBlade1Model = glm::translate(bigBlade1Model, glm::vec3(0, bodySize.y - 0.3, 0));
    bigBlade2Mesh = bigBlade1Mesh;
    bigBlade2Model = bigBlade1Model;
    bigBlade2Model = glm::rotate(bigBlade2Model, glm::radians(90.0f), glm::vec3(0, 1, 0));

    tailMesh = CreateCube(tailSize, bodyColor, "tail");
    tailModel = glm::translate(tailModel, glm::vec3(bodySize.x, 0, 0));

    smallBlade1Mesh = CreateCube(smallBladeSize,propColor,"smallBlade");
    smallBlade1Model = glm::translate(smallBlade1Model,glm::vec3(tailSize.x/2.0f - 0.2 + bodySize.x, tailSize.y / 2.0f , -tailSize.z/2.0f));
    smallBlade2Mesh = smallBlade1Mesh;
    smallBlade2Model = smallBlade1Model;
    smallBlade2Model = glm::rotate(smallBlade2Model, glm::radians(90.0f), glm::vec3(0, 0, 1));

}


void Helicopter::RotateProps(float deltaTimeSeconds)
{
    bigBlade1Model = glm::rotate(bigBlade1Model, glm::radians(50.f * deltaTimeSeconds + 15), glm::vec3(0, 1, 0));
    bigBlade2Model = glm::rotate(bigBlade2Model, glm::radians(50.f * deltaTimeSeconds + 15), glm::vec3(0, 1, 0));

    smallBlade1Model = glm::rotate(smallBlade1Model, glm::radians(50.f * deltaTimeSeconds + 15), glm::vec3(0, 0, 1));
    smallBlade2Model = glm::rotate(smallBlade2Model, glm::radians(50.f * deltaTimeSeconds + 15), glm::vec3(0, 0, 1));
}

Mesh* Helicopter::CreateCube(glm::vec3 size, glm::vec3 color, std::string name)
{
    vector<VertexFormat> vertices
    {
        VertexFormat(glm::vec3(-0.5, -0.5, 0.5)*size, color),
        VertexFormat(glm::vec3(0.5, -0.5, 0.5)*size, color),
        VertexFormat(glm::vec3(-0.5, 0.5, 0.5)*size, color),
        VertexFormat(glm::vec3(0.5, 0.5, 0.5)*size, color),
        VertexFormat(glm::vec3(-0.5, -0.5, -0.5)*size, color),
        VertexFormat(glm::vec3(0.5, -0.5, -0.5)*size, color),
        VertexFormat(glm::vec3(-0.5, 0.5, -0.5)*size, color),
        VertexFormat(glm::vec3(0.5, 0.5, -0.5)*size, color),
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

void lab::Helicopter::RenderMesh(Shader* shader, gfxc::Camera* camera, Texture2D* texture, float deltaTime)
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

    {
        glUniform3fv(glGetUniformLocation(shader->program, "helipos"), 1, glm::value_ptr(glm::vec3(currentPos)));
    }

    if (texture)
    {

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 0);
    }
    
    glm::mat4 fakebodyModel = glm::translate(bodyModel, glm::vec3(0, height, 0));
    {
        GLint loc_modelBody_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelBody_matrix, 1, GL_FALSE, glm::value_ptr(fakebodyModel));


        glBindVertexArray(bodyMesh->GetBuffers()->m_VAO);
        glDrawElements(bodyMesh->GetDrawMode(), static_cast<int>(bodyMesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    {
     
        GLint loc_modelBigBlade1_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelBigBlade1_matrix, 1, GL_FALSE, glm::value_ptr(fakebodyModel *bigBlade1Model));

        glBindVertexArray(bigBlade1Mesh->GetBuffers()->m_VAO);
        glDrawElements(bigBlade1Mesh->GetDrawMode(), static_cast<int>(bigBlade1Mesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    {
        GLint loc_modelBigBlade2_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelBigBlade2_matrix, 1, GL_FALSE, glm::value_ptr(fakebodyModel * bigBlade2Model));

        glBindVertexArray(bigBlade2Mesh->GetBuffers()->m_VAO);
        glDrawElements(bigBlade2Mesh->GetDrawMode(), static_cast<int>(bigBlade2Mesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    {
        GLint loc_modelTail_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelTail_matrix, 1, GL_FALSE, glm::value_ptr(fakebodyModel * tailModel));

        glBindVertexArray(tailMesh->GetBuffers()->m_VAO);
        glDrawElements(tailMesh->GetDrawMode(), static_cast<int>(tailMesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    {
        GLint loc_modelSmallBlade1_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelSmallBlade1_matrix, 1, GL_FALSE, glm::value_ptr(fakebodyModel * smallBlade1Model));

        glBindVertexArray(smallBlade1Mesh->GetBuffers()->m_VAO);
        glDrawElements(smallBlade1Mesh->GetDrawMode(), static_cast<int>(smallBlade1Mesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    {
        GLint loc_modelSmallBlade2_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelSmallBlade2_matrix, 1, GL_FALSE, glm::value_ptr(fakebodyModel * smallBlade2Model));

        glBindVertexArray(smallBlade2Mesh->GetBuffers()->m_VAO);
        glDrawElements(smallBlade2Mesh->GetDrawMode(), static_cast<int>(smallBlade2Mesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    RotateProps(deltaTime);
}
void lab::Helicopter::UpdatePos(float deltaTime, glm::vec3& targetPos)
{
    glm::vec3 dir = glm::normalize(targetPos - currentPos);

    if(abs(targetPos.x - currentPos.x) > 0.1 && abs(targetPos.z - currentPos.z) > 0.1)
    {
        currentPos += dir * deltaTime * speed;
        bodyModel = glm::translate(glm::mat4(1), currentPos); 
        bodyModel = glm::scale(bodyModel, glm::vec3(0.5f));
        angle = atan2(dir.x, dir.z);
        bodyModel = glm::rotate(bodyModel, angle + glm::radians(90.f), glm::vec3(0, 1, 0));      
    }
    else 
    {
        marker->active = false;
    }
}

void lab::Helicopter::SetPos(glm::vec3 pos)
{
    currentPos = pos;
    bodyModel = glm::translate(glm::mat4(1), currentPos);
    bodyModel = glm::scale(bodyModel, glm::vec3(0.5f));
}

glm::vec3& lab::Helicopter::GetPos()
{
    return currentPos;
}



