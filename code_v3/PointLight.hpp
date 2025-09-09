//
// Created by Göksu Güvendiren on 2019-05-14.
//

#pragma once

#include "Vector.hpp"

class PointLight
{
public:
    PointLight(const Vector3f &p, const Vector3f &i) : position(p), intensity(i) {}
    virtual ~PointLight() = default;
    Vector3f position;
    Vector3f intensity;
     Ray generateRay() const {
        Vector3f direction = getRandomDirectionInSphere();
        return Ray(position, direction);
    }

    private:
    // 生成一个单位球内的随机方向
    Vector3f getRandomDirectionInSphere() const {
        float u = get_random_float();
        float v = get_random_float();
        float theta = 2 * M_PI * u;
        float phi = acos(2 * v - 1);
        float x = sin(phi) * cos(theta);
        float y = sin(phi) * sin(theta);
        float z = cos(phi);
        return Vector3f(x, y, z).normalized();
    }
};

