#include <cassert>
#include <cmath>
#include <memory>

#include "../input_handler.h"

int main() {
    auto camera = std::make_shared<Camera>(
        glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f),
        45.0f, 4.0f / 3.0f, -90.0, 0.0, 800, 600);
    InputHandler input(camera);
    SDL_MouseMotionEvent motion{};

    motion.x = 400;
    motion.y = 300;
    motion.xrel = 100;
    input.handleMouseMotion(motion);
    assert(input.cameraUpdated);
    assert(std::abs(camera->yaw - (-82.0)) < 0.001);

    motion.xrel = 4400;
    input.handleMouseMotion(motion);
    assert(std::abs(camera->yaw - 270.0) < 0.001);
    assert(glm::length(camera->cameraFront - glm::vec3(0.0f, 0.0f, -1.0f)) < 0.001f);

    motion.xrel = -4500;
    input.handleMouseMotion(motion);
    assert(std::abs(camera->yaw - (-90.0)) < 0.001);

    motion.xrel = 0;
    motion.yrel = -2000;
    input.handleMouseMotion(motion);
    assert(camera->pitch == 89.0);
    motion.yrel = 4000;
    input.handleMouseMotion(motion);
    assert(camera->pitch == -89.0);
}
