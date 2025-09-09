#ifndef VOLUME_H
#define VOLUME_H

#include "Vector.hpp" // 假设你有一个定义Vector3f的头文件

struct Volume {
    float density;           // 体积密度
    Vector3f scattering;     // 体积散射系数
    Vector3f absorption;     // 体积吸收系数
    Vector3f color;          // 体积颜色，新增成员
};

#endif // VOLUME_H
