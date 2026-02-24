#pragma once

#include <string>
#include <unordered_map>

#include "components/simple_scene.h"
#include "components/transform.h"
#include "assets/helicopter/helicopter.h"
#include "assets/marker/marker.h"
#include "assets/tree/tree.h"

namespace lab
{
    class Tema : public gfxc::SimpleScene
    {
    public:
        Tema();
        ~Tema();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void CreateFramebuffer(int width, int height);
        void FrameEnd() override;
        void DrawObjects(glm::mat4 modelMatrix, float deltaTime);
        void RenderSimpleMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, Texture2D* texture1 = NULL, Texture2D* texture2 = NULL, Texture2D* texture3 = NULL, Texture2D* texture4 = NULL);

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        Texture2D* LoadTexture(const char* imagePath);
        void LoadShader(const std::string& name);
        unsigned int data_texture;
        unsigned int framebuffer_object;
        unsigned int color_texture;
        unsigned int depth_texture;
        Helicopter* helicopter;
        Marker* marker;
        std::vector <Tree> trees;
        std::unordered_map<std::string, Texture2D*> mapTextures;
    };
}   // namespace lab
