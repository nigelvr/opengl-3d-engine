#include <cassert>
#include <cmath>
#include <memory>

#include <Qt>

#include "../input_handler.h"

int main() {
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
