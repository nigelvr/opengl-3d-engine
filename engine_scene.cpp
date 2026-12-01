#include "engine_scene.h"

#include <GL/glew.h>

#include <QCoreApplication>
#include <QTimer>

#include <cstdio>
#include <filesystem>
#include <system_error>
#include <utility>

#include "renderable.h"
#include "world.h"

EngineScene::EngineScene(std::string objfile, bool debug, bool screenshot)
    : objfile(std::move(objfile)), debug(debug), screenshot(screenshot)
{}

EngineScene::~EngineScene() = default;

bool EngineScene::initialize()
{
    glewExperimental = GL_TRUE;
    GLenum error = glewInit();
    if (error != GLEW_OK) {
        std::fprintf(stderr, "Failed to initialize GLEW: %s\n", glewGetErrorString(error));
        return false;
    }
    glEnable(GL_DEPTH_TEST);
    world = std::make_unique<World>("config.json");
    world->addLightSource(glm::vec3(0.0f, -1.0f, 0.0f));
    world->addLightSource(glm::vec3(0.0f, 1.0f, 0.0f));
    world->shader->installVec3("lightColor", glm::vec3(1.0f));
    world->shader->installInt("numLights", 2);
    world->shader->installBool("useTexture", true);
    mesh = std::make_unique<Mesh>(objfile, glm::vec3(0.0f), glm::vec3(0.0f, 0.5f, 1.0f));
    return mesh->hasBounds;
}

void EngineScene::resize(int width, int height)
{
    if (!world || width <= 0 || height <= 0) return;
    glViewport(0, 0, width, height);
    world->camera->screenWidth = width;
    world->camera->screenHeight = height;
    world->camera->ar = static_cast<float>(width) / height;
    if (!cameraFitted) {
        if (!world->camera->fitToBoundingBox(mesh->boundingBoxMin, mesh->boundingBoxMax)) {
            QTimer::singleShot(0, QCoreApplication::instance(), [] { QCoreApplication::exit(1); });
            return;
        }
        cameraFitted = true;
    }
}

void EngineScene::render(float deltaSeconds, long long elapsedMilliseconds)
{
    if (!world || !mesh) return;
    world->camera->setCamSpeed(deltaSeconds);
    world->ih->processInput();

    if (debug) {
        const auto& camera = *world->camera;
        std::printf("cam = %f %f %f ; yaw = %f ; pitch = %f\n",
                    camera.cameraPos.x, camera.cameraPos.y, camera.cameraPos.z,
                    camera.yaw, camera.pitch);
    }

    world->shader->installM4("view", world->camera->viewMatrix());
    world->shader->installM4("projection", world->camera->projectionMatrix());
    world->shader->installVec3("cameraPos", world->camera->cameraPos);
    world->clearScreen();
    world->updateLights();
    mesh->draw(world->shader, false);

    if (world->ih->cameraUpdated && screenshot) {
        std::error_code error;
        std::filesystem::create_directories("png", error);
        if (error) {
            std::fprintf(stderr, "Failed to create screenshot directory: %s\n", error.message().c_str());
        } else {
            char filename[256];
            std::snprintf(filename, sizeof(filename), "png/%f_%f_%f_%f_%f_%lld.png",
                          world->camera->cameraPos.x, world->camera->cameraPos.y,
                          world->camera->cameraPos.z, world->camera->yaw,
                          world->camera->pitch, elapsedMilliseconds);
            world->screenShot(filename);
        }
    }
    world->ih->cameraUpdated = false;
}

void EngineScene::keyPress(int key, bool autoRepeat)
{
    if (world) world->ih->keyPress(key, autoRepeat);
}

void EngineScene::keyRelease(int key, bool autoRepeat)
{
    if (world) world->ih->keyRelease(key, autoRepeat);
}

void EngineScene::clearKeys()
{
    if (world) world->ih->clearKeys();
}

void EngineScene::mouseMotion(float xoffset, float yoffset)
{
    if (world) world->ih->handleMouseMotion(xoffset, yoffset);
}
