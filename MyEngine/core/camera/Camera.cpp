

//
// Created by wesbr on 09/10/2026.
//

#include "./Camera.h"

#include <glm/ext/matrix_clip_space.hpp>

namespace core::camera {
    Camera::Camera(glm::vec3 pos, glm::vec3 target, glm::vec3 up, float viewAngle, float near, float far, int width, int height) {
        this->_cameraPos = pos;
        this->_worldUp = up;

        this->_cameraUp = up;
        this->_cameraFront = glm::normalize(target - pos);
        this->_cameraRight = glm::normalize(glm::cross(_cameraFront, _cameraUp));

        this->_yaw   = glm::degrees(atan2(_cameraFront.z, _cameraFront.x));
        this->_pitch = glm::degrees(asin(_cameraFront.y));

        this->_viewAngle = viewAngle;
        this->_near = near;
        this->_far = far;

        this->_width = width;
        this->_height = height;

        CalculatePVMatrix();
    }

    void Camera::Rotate(float const _yawOffset, float const _pitchOffset) {
        _yaw   += _yawOffset;
        _pitch = glm::clamp(_pitch + _pitchOffset, -89.0f, 89.0f);

        glm::vec3 front;
        front.x = cos(glm::radians(_yaw)) * cos(glm::radians(_pitch));
        front.y = sin(glm::radians(_pitch));
        front.z = sin(glm::radians(_yaw)) * cos(glm::radians(_pitch));

        _cameraFront = glm::normalize(front);
        _cameraRight = glm::normalize(glm::cross(_cameraFront, _worldUp));
        _cameraUp    = glm::normalize(glm::cross(_cameraRight, _cameraFront));

        CalculatePVMatrix();
    }

    void Camera::Translate(glm::vec3 direction, float speed) {
        direction *= speed;
        glm::vec3 worldDir = _cameraRight * direction.x + _cameraUp * direction.y + _cameraFront * direction.z;

        _cameraPos += worldDir;
        CalculatePVMatrix();
    }

    void Camera::CalculatePVMatrix() {
        this->view = glm::lookAt(_cameraPos, _cameraPos + _cameraFront, _cameraUp);
        this->projection = glm::perspective(glm::radians(_viewAngle), static_cast<float>(_width) / static_cast<float>(_height), _near, _far);
        this->PVMatrix = projection * view;
    }

    glm::mat4 Camera::GetViewMatrix() const {
        return view;
    }
    glm::mat4 Camera::GetProjectionMatrix() const {
        return projection;
    }
    glm::mat4 Camera::GetPVMatrix() const {
        return PVMatrix;
    }
}
