#ifndef PHOTON_HPP
#define PHOTON_HPP

#include "Vector.hpp"  // 假设有一个用于向量运算的头文件

struct Photon {
    Vector3f position;
    Vector3f direction;
    Vector3f power; // 光子的能量
};

#endif // PHOTON_HPP
