#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <fstream>
#include <iostream>
#include "common.h"

Camera::Camera() {}

Camera::Camera(glm::vec3 cPos, glm::vec3 cFront, glm::vec3 cUp,
               float cFov, float cAr, double cYaw, double cPitch,
               int cScrWidth, int cScrHeight)
    : cameraPos(cPos), cameraFront(cFront), cameraUp(cUp),
      fov(cFov), ar(cAr), yaw(cYaw), pitch(cPitch),
      camSpeed(2.0f), screenWidth(cScrWidth), screenHeight(cScrHeight)
{
    updateFront();
}

Camera::Camera(std::string jsonPath) {
    json config;

    try {
        config = jsonData(jsonPath)["camera"];
    } catch (const json::parse_error& e) {
        std::cerr << e.what() << "\n";
        throw e;
    }

    cameraPos = parseVec3(config, "camera_pos");
    cameraFront = parseVec3(config, "camera_front");
    cameraUp = parseVec3(config, "camera_up");
    screenWidth = config["screen_w"].get<int>();
    screenHeight = config["screen_h"].get<int>();
    ar = (float)screenWidth / (float)screenHeight;
    yaw = config["yaw"].get<double>();
    pitch = config["pitch"].get<double>();
    fov = config["fov"].get<float>();
}


glm::mat4 Camera::viewMatrix() {
    return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

glm::mat4 Camera::projectionMatrix() {
    return glm::perspective(glm::radians(fov), ar, 0.1f, farPlane);
}

void Camera::setCamSpeed(float s) {
    camSpeed = s;
}

void Camera::moveForward() {
    cameraPos += static_cast<float>(camSpeed) * cameraFront;
}

void Camera::moveBackward() {
    cameraPos -= static_cast<float>(camSpeed) * cameraFront;
}

void Camera::moveLeft()
{
    glm::vec3 right = glm::normalize(glm::cross(cameraFront, cameraUp));
    cameraPos -= right * camSpeed;
}

void Camera::moveRight()
{
    glm::vec3 right = glm::normalize(glm::cross(cameraFront, cameraUp));
    cameraPos += right * camSpeed;
}

void Camera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch)
{
    constexpr float sensitivity = 0.08f;
    yaw   += xoffset * sensitivity;
    pitch += yoffset * sensitivity;

    if (constrainPitch) {
        if (pitch > 89.0) pitch = 89.0;
        if (pitch < -89.0) pitch = -89.0;
    }

    updateFront();
}

void Camera::updateFront() {
    glm::vec3 front;
    double yawRad = glm::radians(yaw);
    double pitchRad = glm::radians(pitch);

    front.x = static_cast<float>(cos(yawRad) * cos(pitchRad));
    front.y = static_cast<float>(sin(pitchRad));
    front.z = static_cast<float>(sin(yawRad) * cos(pitchRad));

    cameraFront = glm::normalize(front);
}

bool Camera::fitToBoundingBox(glm::vec3 boxMin, glm::vec3 boxMax) {
    if (!std::isfinite(fov) || fov <= 0.0f || fov >= 180.0f ||
        !std::isfinite(ar) || ar <= 0.0f) {
        std::cerr << "Cannot frame mesh with invalid camera field of view or aspect ratio\n";
        return false;
    }

    glm::vec3 size = boxMax - boxMin;
    glm::vec3 center = boxMin + size * 0.5f;
    yaw = size.z > size.x ? 180.0 : -90.0;
    pitch = 0.0;
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    updateFront();

    const glm::vec3 right = glm::normalize(glm::cross(cameraFront, cameraUp));
    const float verticalLimit = std::tan(glm::radians(fov) * 0.5f) * 0.8f;
    const float horizontalLimit = verticalLimit * ar;
    float distance = 0.0f;
    float furthestOffset = 0.0f;
    for (int i = 0; i < 8; ++i) {
        glm::vec3 corner((i & 1) ? boxMax.x : boxMin.x,
                         (i & 2) ? boxMax.y : boxMin.y,
                         (i & 4) ? boxMax.z : boxMin.z);
        glm::vec3 offset = corner - center;
        float depth = glm::dot(offset, cameraFront);
        distance = glm::max(distance, std::abs(glm::dot(offset, right)) / horizontalLimit - depth);
        distance = glm::max(distance, std::abs(glm::dot(offset, cameraUp)) / verticalLimit - depth);
        distance = glm::max(distance, 0.11f - depth);
        furthestOffset = glm::max(furthestOffset, depth);
    }
    if (!std::isfinite(distance)) {
        std::cerr << "Cannot frame mesh with these camera settings\n";
        return false;
    }
    cameraPos = center - cameraFront * distance;
    farPlane = glm::max(100.0f, (distance + furthestOffset) * 1.1f);
    return true;
}