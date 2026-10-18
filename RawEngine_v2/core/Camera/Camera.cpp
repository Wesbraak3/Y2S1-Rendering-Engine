

//
// Created by wesbr on 09/10/2026.
//

#include "./Camera.h"

#include <glm/ext/matrix_clip_space.hpp>

namespace core {
    Camera::Camera(glm::vec3 pos, glm::vec3 target, glm::vec3 up, float viewAngle, float near, float far, int width, int height) {
        this->_cameraPos = pos;
        this->_cameraFront = glm::normalize(target - pos);;
        this->_cameraUp = up;

        this->_viewAngle = viewAngle;

        this->_near = near;
        this->_far = far;

        this->_width = width;
        this->_height = height;

        //glm::vec3 cameraDirection = glm::normalize(pos - target);
        //glm::vec3 cameraRight = glm::normalize(glm::cross(up, cameraDirection));
        //this->cameraUp = glm::cross(cameraDirection, cameraRight);

        CalculatePVMatrix();
        // this->view = glm::lookAt(_cameraPos, _cameraTarget, _cameraUp);
        // this->projection = glm::perspective(glm::radians(_viewAngle), static_cast<float>(_width) / static_cast<float>(_height), _near, _far);
        // this->PVMatrix = projection * view;
    }

    void Camera::Translate(glm::vec3 direction , float speed) {
        this->_cameraPos += glm::normalize(direction) * speed;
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
