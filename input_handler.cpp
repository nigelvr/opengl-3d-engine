#include "input_handler.h"

#include <Qt>

InputHandler::InputHandler(std::shared_ptr<Camera> camera)
    : camera(std::move(camera))
{}

void InputHandler::keyPress(int key, bool autoRepeat)
{
    if (!autoRepeat) pressedKeys.insert(key);

    switch (key) {
        case Qt::Key_Left:
            camera->processMouseMovement(-12.5f, 0.0f, true);
            cameraUpdated = true;
            break;
        case Qt::Key_Right:
            camera->processMouseMovement(12.5f, 0.0f, true);
            cameraUpdated = true;
            break;
        case Qt::Key_Down:
            camera->cameraPos.y -= 1.0f;
            cameraUpdated = true;
            break;
        case Qt::Key_Up:
            camera->cameraPos.y += 1.0f;
            cameraUpdated = true;
            break;
    }
}

void InputHandler::keyRelease(int key, bool autoRepeat)
{
    if (!autoRepeat) pressedKeys.remove(key);
}

void InputHandler::clearKeys()
{
    pressedKeys.clear();
}

void InputHandler::processInput()
{
    if (pressedKeys.contains(Qt::Key_W)) { camera->moveForward(); cameraUpdated = true; }
    if (pressedKeys.contains(Qt::Key_S)) { camera->moveBackward(); cameraUpdated = true; }
    if (pressedKeys.contains(Qt::Key_A)) { camera->moveLeft(); cameraUpdated = true; }
    if (pressedKeys.contains(Qt::Key_D)) { camera->moveRight(); cameraUpdated = true; }
}

void InputHandler::handleMouseMotion(float xoffset, float yoffset)
{
    camera->processMouseMovement(xoffset, yoffset, true);
    cameraUpdated = true;
}
