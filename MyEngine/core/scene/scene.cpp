//
// Created by wesbr on 30/12/2026.
//

#include "./scene.h"

namespace {
    std::string readFileToString(const std::string &filePath) {
        std::ifstream fileStream(filePath, std::ios::in);
        if (!fileStream.is_open()) {
            printf("Could not open file: %s\n", filePath.c_str());
            return "";
        }
        std::stringstream buffer;
        buffer << fileStream.rdbuf();
        return buffer.str();
    }

    GLuint generateShader(const std::string &shaderPath, GLenum shaderType) {
        printf("Loading shader: %s\n", shaderPath.c_str());
        const std::string shaderText = readFileToString(shaderPath);
        const GLuint shader = glCreateShader(shaderType);
        const char *source = shaderText.c_str();
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            printf("Error! Shader issue [%s]: %s\n", shaderPath.c_str(), infoLog);
        }
        return shader;
    }

    GLuint createProgram(const std::string &vertexPath, const std::string &fragmentPath) {
        const GLuint vertex = generateShader(vertexPath, GL_VERTEX_SHADER);
        const GLuint fragment = generateShader(fragmentPath, GL_FRAGMENT_SHADER);

        const GLuint program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glLinkProgram(program);

        GLint success = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetProgramInfoLog(program, 512, nullptr, infoLog);
            printf("Error! Making Shader Program: %s\n", infoLog);
        }

        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return program;
    }
}

namespace core::scene {
    scene::scene(std::string name) {
        this->name = std::move(name);

        Load();
    }

    scene::~scene() {
        glDeleteProgram(modelShaderProgram);
        glDeleteProgram(textureShaderProgram);
    }

    // unsigned int modelShaderProgram = glCreateProgram();
    //const unsigned int textureShaderProgram = glCreateProgram();

    void scene::Load() {
        modelShaderProgram = createProgram("shaders/modelVertex.vs", "shaders/fragment.fs");
        textureShaderProgram = createProgram("shaders/modelVertex.vs", "shaders/texture.fs");

        mvpMatrixUniform = glGetUniformLocation(modelShaderProgram, "mvpMatrix");
        textureModelUniform = glGetUniformLocation(textureShaderProgram, "mvpMatrix");
        textureUniform = glGetUniformLocation(textureShaderProgram, "text");

        core::Mesh quad = core::Mesh::generateQuad();
        quadModel = std::make_unique<core::Model>(std::vector<core::Mesh>{quad});
        quadModel->translate(glm::vec3(0.0f, 0.0f, -2.5f));
        quadModel->scale(glm::vec3(5.0f, 5.0f, 1.0f));

        suzanne = std::make_unique<core::Model>(
            core::AssimpLoader::loadModel("models/nonormalmonkey.obj"));
        cmgtGatoTexture = std::make_unique<core::Texture>("textures/CMGaTo_crop.png");
    }

    void scene::update(float dt) {
        suzanne->rotate(glm::vec3(0.0f, 1.0f, 0.0f), glm::radians(rotationStrength) * dt);
    }

    void scene::render(const glm::mat4 &pvMatrix, GLenum drawMode) const {
        glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Textured quad
        glUseProgram(textureShaderProgram);
        glUniformMatrix4fv(textureModelUniform, 1, GL_FALSE,
                           glm::value_ptr(pvMatrix * quadModel->getModelMatrix()));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, cmgtGatoTexture->getId());
        glUniform1i(textureUniform, 0);
        quadModel->render(drawMode);

        // 3D model
        glUseProgram(modelShaderProgram);
        glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE,
                           glm::value_ptr(pvMatrix * suzanne->getModelMatrix()));
        suzanne->render(drawMode);
        glBindVertexArray(0);
    }

    void scene::save() {

    }
}