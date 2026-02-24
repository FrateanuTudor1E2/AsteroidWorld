#include "lab/tema/tema.h"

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


Tema::Tema()
{
}


Tema::~Tema()
{
}


void Tema::Init() 
{
    helicopter = new Helicopter();
    helicopter->Init();
    marker = new Marker();
    marker->Init();

    helicopter->marker = marker;
    marker->SetPos(glm::vec3(50.f, 0, 50.f));
    helicopter->SetPos(glm::vec3(50.f, 0, 50.f));
    helicopter->UpdatePos(Engine::GetElapsedTime(), glm::vec3(50.f, 0, 50.f));

    DrawObjects(glm::mat4(1), Engine::GetElapsedTime());
    

    for (float i = 0; i < 20; i++) 
    {
        Tree tree;
        tree.Init();
        tree.SetId(i);
        tree.SetPos(glm::vec3(fmod(rand(), 100.0f), 0.5f, fmod(rand(), 100.0f)));
        trees.push_back(tree);
  
    }

    CreateFramebuffer(window->GetResolution().x, window->GetResolution().y);

    {
        vector<VertexFormat> vertices;
        vector<unsigned int> indices;

     
        for (int i = 0; i < 100; i++)
        {
            for (int j = 0; j < 100; j++)
            {
                vertices.push_back(VertexFormat(glm::vec3(i, 0.0f, j), glm::vec3(0,1,0), glm::vec3(0), glm::vec2(i/100.f, j/100.f)));
               
            }
        }
        
        for(int i = 0; i < 99;i++)
            for (int j = 0; j < 99; j++)
            {
                indices.push_back(i * 100 + j);
                indices.push_back(i * 100 + j + 1);
                indices.push_back((i + 1) * 100 + j);
                indices.push_back((i + 1) * 100 + j);
                indices.push_back(i * 100 + j + 1);
                indices.push_back((i + 1) * 100 + j + 1);
             
            }


        Mesh* mesh = new Mesh("terrain");
        mesh->InitFromData(vertices, indices);
        meshes[mesh->GetMeshID()] = mesh;
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D("src/lab/lab08/images/snow.jpg");
        mapTextures["snow"] = texture;
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D("src/lab/lab08/images/water.jpg");
        mapTextures["water"] = texture;
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D("assets/textures/ground.jpg");
        mapTextures["ground"] = texture;
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D("src/lab/tema/assets/textures/TreeTexture/bark.jpg");
        mapTextures["bark"] = texture;
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D("src/lab/tema/assets/textures/TreeTexture/leaves.jpg");
        mapTextures["leaves"] = texture;
    }
    {
        Texture2D* texture = new Texture2D();
        texture->Load2D("assets/textures/heightmap.png");
        mapTextures["height3"] = texture;
    }

    LoadShader("TerrainShader");
    LoadShader("Helicopter");
    LoadShader("Marker");
    LoadShader("Tree");
    
}
void Tema::LoadShader(const std::string& name)
{
    std::string shaderPath = PATH_JOIN(window->props.selfDir, "src/lab/tema", "assets", "shaders");

    //// Create a shader program
    {
        Shader* shader = new Shader(name);
        shader->AddShader(PATH_JOIN(shaderPath, name + ".VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(shaderPath, name + ".FS.glsl"), GL_FRAGMENT_SHADER);

        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }
}

void Tema::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema::RenderSimpleMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, Texture2D* texture1, Texture2D* texture2, Texture2D* texture3, Texture2D* texture4)
{
    if (!mesh || !shader || !shader->GetProgramID())
        return;

    // Render an object using the specified shader and the specified position
    glUseProgram(shader->program);

    // Bind model matrix
    GLint loc_model_matrix = glGetUniformLocation(shader->program, "Model");
    glUniformMatrix4fv(loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // Bind view matrix
    glm::mat4 viewMatrix = GetSceneCamera()->GetViewMatrix();
    int loc_view_matrix = glGetUniformLocation(shader->program, "View");
    glUniformMatrix4fv(loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // Bind projection matrix
    glm::mat4 projectionMatrix = GetSceneCamera()->GetProjectionMatrix();
    int loc_projection_matrix = glGetUniformLocation(shader->program, "Projection");
    glUniformMatrix4fv(loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    
    float elapsedTime = Engine::GetElapsedTime();

    int elapsedTime_location = glGetUniformLocation(shader->program, "elapsedTime");
    glUniform1f(elapsedTime_location, elapsedTime);

    glm::vec3 helipos = helicopter->GetPos();
    glUniform3fv(glGetUniformLocation(shader->program, "helipos"),1,glm::value_ptr(glm::vec3(helipos)));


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

    if (texture4)
    {
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, texture4->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_4"), 3);
    }

    // Draw the object
    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElements(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0);
}

void Tema::Update(float deltaTimeSeconds)
{

    auto camera = GetSceneCamera();

    // camera realtive position to helicopter
    glm::vec3 relativeCameraPosition = glm::vec3(7,10,0);

    // world space helicopter position
    camera->SetPositionAndRotation(
        helicopter->GetPos() + relativeCameraPosition,
        glm::quatLookAt(-glm::normalize(relativeCameraPosition), glm::vec3(0, 1, 0))
    );

    glm::mat4 modelMatrix = glm::mat4(1);
    

    {

        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_object);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glViewport(0, 0, window->GetResolution().x, window->GetResolution().y);
        DrawObjects(modelMatrix,deltaTimeSeconds);

        glBindFramebuffer(GL_READ_FRAMEBUFFER, framebuffer_object);
        glReadBuffer(GL_COLOR_ATTACHMENT0);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

        glBlitFramebuffer(0, 0, window->GetResolution().x, window->GetResolution().y, 0, 0, window->GetResolution().x, window->GetResolution().y, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
    helicopter->UpdatePos(deltaTimeSeconds, marker->GetPos());
    
   
}

void Tema::CreateFramebuffer(int width, int height) {
    glGenFramebuffers(1, &framebuffer_object);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_object);


    glGenTextures(1, &color_texture);
    glBindTexture(GL_TEXTURE_2D, color_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + 0, color_texture, 0);

    glGenTextures(1, &depth_texture);
    glBindTexture(GL_TEXTURE_2D, depth_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depth_texture, 0);

    glGenTextures(1, &data_texture);
    glBindTexture(GL_TEXTURE_2D, data_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, width, height, 0, GL_RGBA, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

    glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1 + 0, data_texture, 0);

    std::vector<GLenum> draw_textures;
    draw_textures.push_back({ GL_COLOR_ATTACHMENT0 + 0 });
    draw_textures.push_back({ GL_COLOR_ATTACHMENT1 + 0 });
    glDrawBuffers(draw_textures.size(), &draw_textures[0]);

    glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Tema::FrameEnd()
{
    
}

void lab::Tema::DrawObjects(glm::mat4 modelMatrix,float deltaTime)
{

    RenderSimpleMesh(meshes["terrain"], shaders["TerrainShader"], modelMatrix, mapTextures["height3"], mapTextures["ground"], mapTextures["snow"], mapTextures["water"]);
    helicopter->RenderMesh(shaders["Helicopter"], GetSceneCamera(), mapTextures["height3"], deltaTime);
    if (marker->active)
    {
        marker->RenderMesh(shaders["Marker"], GetSceneCamera(), mapTextures["height3"], helicopter->GetPos(), deltaTime);
    }
    for (Tree tree : trees) 
    {
        tree.CreateTreeAtPos(shaders["Tree"], GetSceneCamera(), helicopter->GetPos(), mapTextures["height3"], mapTextures["bark"], mapTextures["leaves"]);
    }
}


void Tema::OnInputUpdate(float deltaTime, int mods)
{

   
}


void Tema::OnKeyPress(int key, int mods)
{
    // Add key press event
}


void Tema::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Tema::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    //// Add mouse button release event
    if (button == 2)
    {
        float data[4];
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_object);
        glReadBuffer(GL_COLOR_ATTACHMENT1);

        glReadPixels(mouseX, window->props.resolution.y - mouseY, 1, 1, GL_RGBA, GL_FLOAT, data);

        glm::vec3 coord = glm::vec3(data[0], data[1], data[2]);
        float id = data[3];
        if (id == -100)
        {
            marker->SetPos(coord);
            marker->active = true;
        }
        if (id >= 0 )
        {
            trees[id].SetPos(glm::vec3(fmod(rand(), 100.0f), 0.5f, fmod(rand(), 100.0f)));
        }
    }
}


void Tema::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
 
}


void Tema::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema::OnWindowResize(int width, int height)
{
}
