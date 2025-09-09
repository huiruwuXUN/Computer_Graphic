//
// Created by goksu on 2/25/20.
//
#include "Scene.hpp"

#pragma once
struct hit_payload
{
    float tNear;
    uint32_t index;
    Vector2f uv;
    Object* hit_obj;
};
struct PathVertex {
    Vector3f position;
    Vector3f normal;
    Vector3f radiance;
    const Material* material;

    PathVertex(const Vector3f& pos, const Vector3f& norm, const Vector3f& rad, const Material* mat)
        : position(pos), normal(norm), radiance(rad), material(mat) {}
};

class Renderer
{
public:
    void Render(const Scene& scene);
   
private:
};
