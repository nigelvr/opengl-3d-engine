#include <cassert>
#include <cmath>
#include <memory>

#include <Qt>

#include "../input_handler.h"

static void checkFraming(glm::vec3 min, glm::vec3 max, float aspect, bool sideView) {
    Camera camera(glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f),
                  45.0f, aspect, -90.0, 0.0, 800, 600);
    assert(camera.fitToBoundingBox(min, max));
    assert((std::abs(camera.cameraFront.x) > 0.99f) == sideView);
    glm::vec3 previousFront = camera.cameraFront;
    camera.processMouseMovement(0.0f, 0.0f, true);
    assert(glm::length(camera.cameraFront - previousFront) < 0.0001f);

    glm::mat4 transform = camera.projectionMatrix() * camera.viewMatrix();
    float largestProjected = 0.0f;
    for (int i = 0; i < 8; ++i) {
        glm::vec3 corner((i & 1) ? max.x : min.x, (i & 2) ? max.y : min.y,
                         (i & 4) ? max.z : min.z);
        glm::vec4 clip = transform * glm::vec4(corner, 1.0f);
        assert(clip.w > 0.0f);
        glm::vec3 ndc = glm::vec3(clip) / clip.w;
        assert(std::abs(ndc.x) <= 0.8001f && std::abs(ndc.y) <= 0.8001f);
        assert(ndc.z >= -1.0f && ndc.z <= 1.0f);
        largestProjected = glm::max(largestProjected, glm::max(std::abs(ndc.x), std::abs(ndc.y)));
    }
    assert(largestProjected > 0.799f);
}

int main() {
    checkFraming(glm::vec3(-1.0f, -0.5f, -0.2f), glm::vec3(1.0f, 0.5f, 0.2f), 4.0f / 3.0f, false);
    checkFraming(glm::vec3(-0.2f, -0.4f, -1.0f), glm::vec3(0.2f, 0.4f, 1.0f), 4.0f / 3.0f, true);
    checkFraming(glm::vec3(2.0f, 3.0f, -1.0f), glm::vec3(4.0f, 4.0f, 1.0f), 0.5f, false);
    checkFraming(glm::vec3(-1.0f), glm::vec3(1.0f), 0.01f, false);

    auto camera = std::make_shared<Camera>(
        glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f),
        45.0f, 4.0f / 3.0f, -90.0, 0.0, 800, 600);
    InputHandler input(camera);

    input.handleMouseMotion(100.0f, 0.0f);
    assert(input.cameraUpdated);
    assert(std::abs(camera->yaw - (-82.0)) < 0.001);
    input.handleMouseMotion(4400.0f, 0.0f);
    assert(std::abs(camera->yaw - 270.0) < 0.001);
    assert(glm::length(camera->cameraFront - glm::vec3(0.0f, 0.0f, -1.0f)) < 0.001f);
    input.handleMouseMotion(-4500.0f, 0.0f);
    assert(std::abs(camera->yaw - (-90.0)) < 0.001);
    input.handleMouseMotion(0.0f, 2000.0f);
    assert(camera->pitch == 89.0);
    input.handleMouseMotion(0.0f, -4000.0f);
    assert(camera->pitch == -89.0);

    camera->setCamSpeed(1.0f);
    auto initial = camera->cameraPos;
    input.keyPress(Qt::Key_W, false);
    input.processInput();
    assert(glm::length(camera->cameraPos - initial) > 0.9f);
    input.keyRelease(Qt::Key_W, true);
    input.processInput();
    auto afterRepeat = camera->cameraPos;
    input.keyRelease(Qt::Key_W, false);
    input.processInput();
    assert(camera->cameraPos == afterRepeat);
    input.keyPress(Qt::Key_W, false);
    input.clearKeys();
    input.processInput();
    assert(camera->cameraPos == afterRepeat);

    double previousYaw = camera->yaw;
    input.keyPress(Qt::Key_Right, false);
    input.keyPress(Qt::Key_Right, true);
    assert(std::abs(camera->yaw - (previousYaw + 2.0)) < 0.001);
    float previousY = camera->cameraPos.y;
    input.keyPress(Qt::Key_Up, false);
    assert(camera->cameraPos.y == previousY + 1.0f);
}
