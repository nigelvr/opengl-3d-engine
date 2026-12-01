#pragma once

#include <memory>
#include <QSet>

#include "camera.h"

class InputHandler {
public:
    explicit InputHandler(std::shared_ptr<Camera> camera);

    void keyPress(int key, bool autoRepeat);
    void keyRelease(int key, bool autoRepeat);
    void clearKeys();
    void processInput();
    void handleMouseMotion(float xoffset, float yoffset);

    bool cameraUpdated = false;

private:
    std::shared_ptr<Camera> camera;
    QSet<int> pressedKeys;
};
