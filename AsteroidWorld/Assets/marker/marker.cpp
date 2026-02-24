#include "lab/tema/tema.h"
#include "lab/tema/assets/marker/marker.h"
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


Marker::Marker()
{
}


Marker::~Marker()
{
}


void Marker::Init() 
{
    cylinderMesh = CreateCube(cylinderSize, color, "cylinder");
    cylinderModel = glm::translate(cylinderModel, glm::vec3(position.x, cylinderSize.y / 2.f, position.z));
    circleMesh = CreateCircle(circleSize.x, color, "circle");
    circleModel = glm::translate(circleModel, glm::vec3(cylinderSize.x - circleSize.x/2.0f, 0, cylinderSize.z - circleSize.z/2.0f));
}


void Marker::Oscillate(float deltaTimeSeconds)
{
    static float time = 0.0f;
    float oscSpeed = 2.0f;
    time += deltaTimeSeconds * oscSpeed;
    cylinderModel = glm::translate(glm::mat4(1), glm::vec3(0, abs(sin(time)) + 1, 0));
}

Mesh* Marker::CreateCube(glm::vec3 size, glm::vec3 color, std::string name)
{
    vector<VertexFormat> vertices
    {
        VertexFormat(glm::vec3(-0.5, -0.5, 0.5) * size, color),
        VertexFormat(glm::vec3(0.5, -0.5, 0.5) * size, color),
        VertexFormat(glm::vec3(-0.5, 0.5, 0.5) * size, color),
        VertexFormat(glm::vec3(0.5, 0.5, 0.5) * size, color),
        VertexFormat(glm::vec3(-0.5, -0.5, -0.5) * size, color),
        VertexFormat(glm::vec3(0.5, -0.5, -0.5) * size, color),
        VertexFormat(glm::vec3(-0.5, 0.5, -0.5) * size, color),
        VertexFormat(glm::vec3(0.5, 0.5, -0.5) * size, color),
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

Mesh* lab::Marker::CreateCircle(float r, glm::vec3 color, std::string name)
{
    const int segments = 100;
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.emplace_back(glm::vec3(0.0f, 0.0f, 0.0f), color);

    for (int i = 0; i < segments; i++)
    {
        float angle = 2.0f * glm::pi<float>() * i / segments;
        float x = r * cos(angle);
        float z = r * sin(angle);
        vertices.emplace_back(glm::vec3(x, 0.0f, z), color);

        if (i > 0) 
        {
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back((i + 1) % segments + 1);
        }
    }
    Mesh* circle = new Mesh(name);
    circle->InitFromData(vertices, indices);
    return circle;
}

void lab::Marker::RenderMesh(Shader* shader, gfxc::Camera* camera, Texture2D* texture, glm::vec3 helipos, float deltaTime)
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

    glUniform3fv(glGetUniformLocation(shader->program, "helipos"), 1, glm::value_ptr(helipos));

    if (texture)
    {

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 0);
    }

    {
        GLint loc_modelBody_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelBody_matrix, 1, GL_FALSE, glm::value_ptr(circleModel*cylinderModel));


        glBindVertexArray(cylinderMesh->GetBuffers()->m_VAO);
        glDrawElements(cylinderMesh->GetDrawMode(), static_cast<int>(cylinderMesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    {

        GLint loc_modelBigBlade1_matrix = glGetUniformLocation(shader->program, "Model");
        glUniformMatrix4fv(loc_modelBigBlade1_matrix, 1, GL_FALSE, glm::value_ptr(circleModel));

        glBindVertexArray(circleMesh->GetBuffers()->m_VAO);
        glDrawElements(circleMesh->GetDrawMode(), static_cast<int>(circleMesh->indices.size()), GL_UNSIGNED_INT, 0);
    }
    Oscillate(deltaTime);
}

void lab::Marker::SetPos(glm::vec3 pos)
{
    position = pos;
    circleModel = glm::translate(glm::mat4(1), position + glm::vec3(0,0.2,0));
    cylinderModel = glm::translate(glm::mat4(1), glm::vec3(position.x, 0, position.z));
}

glm::vec3& lab::Marker::GetPos()
{
    return position;
}




