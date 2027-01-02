#pragma once
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>

//
// Created by wesbr on 09/10/2026.

namespace core::camera {
    class camera {
    public:
        camera(glm::vec3 pos, glm::vec3 target, glm::vec3 up, float viewAngle, float near, float far, int width, int height);

        ~camera() = default;

        glm::vec3 Front() const { return _cameraFront; }
        glm::vec3 Right() const { return _cameraRight; }
        glm::vec3 Up() const { return _cameraUp; }

        void Translate(glm::vec3 direction, float speed);
        void Rotate(float _yawOffset, float _pitchOffset);

        glm::mat4 GetViewMatrix() const;
        glm::mat4 GetProjectionMatrix() const;
        glm::mat4 GetPVMatrix() const;

    private:
        glm::vec3 _cameraPos{};
        glm::vec3 _worldUp{};

        float _yaw;
        float _pitch;

        glm::vec3 _cameraUp{};
        glm::vec3 _cameraRight{};
        glm::vec3 _cameraFront{};

        float _viewAngle;
        float _near, _far;
        int _width, _height;

        glm::mat4 view{};
        glm::mat4 projection{};
        glm::mat4 PVMatrix{};

        void CalculatePVMatrix();
    };
}