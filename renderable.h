#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <cstddef>

#include "shader.h"

class Shader;

struct Vertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;

    Vertex(glm::vec3 v, glm::vec3 n, glm::vec2 u) {
        this->pos = v;
        this->normal = n;
        this->uv = u;
    }
};

class Renderable {
public:
    glm::mat4 model;
    glm::vec3 color;
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    unsigned int VAO_edges = 0, EBO_edges = 0; // for wireframe
    unsigned int numVertexIndices = 0;
    unsigned int numEdgeIndices = 0;
    unsigned int diffuseTexID = 0;
    
    glm::vec3 boundingBoxMin = glm::vec3(0.0f);
    glm::vec3 boundingBoxMax = glm::vec3(0.0f);
    bool hasBounds = false;

    virtual void draw(std::shared_ptr<Shader> shader, bool wireFrame);
    virtual ~Renderable() = default;
};

class Mesh : public Renderable {
public:
    Mesh(std::string objfile, glm::vec3 position, glm::vec3 color);
    ~Mesh() override;
};