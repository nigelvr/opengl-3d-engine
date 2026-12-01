#pragma once

#include <memory>
#include <string>

class Mesh;
class World;

class EngineScene {
public:
    EngineScene(std::string objfile, bool debug, bool screenshot);
    ~EngineScene();

    bool initialize();
    void resize(int width, int height);
    void render(float deltaSeconds, long long elapsedMilliseconds);
    void keyPress(int key, bool autoRepeat);
    void keyRelease(int key, bool autoRepeat);
    void clearKeys();
    void mouseMotion(float xoffset, float yoffset);

private:
    std::string objfile;
    bool debug;
    bool screenshot;
    bool cameraFitted = false;
    std::unique_ptr<World> world;
    std::unique_ptr<Mesh> mesh;
};
