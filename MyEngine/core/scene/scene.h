//
// Created by wesbr on 30/12/2026.
//

#pragma once
#include <sstream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include "../texture.h"
#include "../mesh.h"
#include "../model.h"
#include "../assimpLoader.h"

namespace core::scene {
    class scene {
    public:
        explicit scene(std::string name);
        ~scene();

        // The scene owns GPU programs, so copying it is not allowed
        scene(const scene&) = delete;
        scene& operator=(const scene&) = delete;

        void update(float dt);
        void render(const glm::mat4& pvMatrix, GLenum drawMode) const;

        void Load();
        void save();

    private:
        std::string name;

        GLuint modelShaderProgram = 0;
        GLuint textureShaderProgram = 0;

        GLint mvpMatrixUniform = -1;
        GLint textureModelUniform = -1;
        GLint textureUniform = -1;

        std::unique_ptr<core::Model> quadModel;
        std::unique_ptr<core::Model> suzanne;
        std::unique_ptr<core::Texture> cmgtGatoTexture;

        glm::vec4 clearColor{0.2f, 0.2f, 0.2f, 1.0f};
        float rotationStrength = 100.0f;
    };
}