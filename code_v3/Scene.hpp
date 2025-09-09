//
// Created by Göksu Güvendiren on 2019-05-14.
//

#pragma once

#include <vector>
#include "Vector.hpp"
#include "Object.hpp"
#include "PointLight.hpp"
#include "AreaLight.hpp"
#include "BVH.hpp"
#include "Ray.hpp"

#include "Volume.h"
#include "Photon.hpp"



class Scene
{
public:
    // setting up options
    int width = 1280;
    int height = 960;
    double fov = 40;
    Vector3f backgroundColor = Vector3f(0.235294, 0.67451, 0.843137);

     // 雾的参数
    float fogDensity = 0.005f;
    Vector3f fogColor = Vector3f(0.5f, 0.5f, 0.5f);

    // sample per pixel
    int spp = 64;
     // 体积属性
    Volume volume; 

    Scene(int w, int h) : width(w), height(h),volume{0.1f, Vector3f(0.5f), Vector3f(0.5f), Vector3f(1.0f)}
    {}

    void Add(Object *object) { objects.push_back(object); }
    void Add(std::unique_ptr<PointLight> light) { lights.push_back(std::move(light)); }
    void initFog() const;

    const std::vector<Object*>& get_objects() const { return objects; }
    const std::vector<std::unique_ptr<PointLight> >&  get_lights() const { return lights; }
    Intersection intersect(const Ray& ray) const;
    BVHAccel *bvh;
    void buildBVH();
    Vector3f castRay(const Ray &ray, int depth) const;
    Vector3f  sampleLight(Intersection &pos, float &pdf) const;


    Vector3f scattering(const Vector3f dir, const double dir_weight) const;
    Vector3f Sample_p(const Vector3f& wo, float g)const;
    void CoordinateSystem(const Vector3f& v, Vector3f* v1, Vector3f* v2)const;
     Vector3f SphericalDirection(float sinTheta, float cosTheta, float phi, const Vector3f& v1, const Vector3f& v2, const Vector3f& v3)const ;


    float absorptionCoefficient = 0.1f; // 吸收系数，根据需要调整

    Vector3f volumetricLighting(const Ray& ray, float start, float end)const;
    Vector3f lightAt(const Vector3f& point)const;
    float mediumDensityAt(const Vector3f& position) const {
        // 这里返回一个常数，实际应用中应该根据环境变化
        return 0.1f;
    } // 根据实际需求实现此函数
    Vector3f extinctionCoefficient(float density)const; // 根据实际需求实现此函数

    std::vector<Vector3f> generatePath(const Ray &ray, int maxDepth) const;
    Vector3f connectPaths(const std::vector<Vector3f> &cameraPath, const std::vector<Vector3f> &lightPath) const;
    double getMediumDensity(const Vector3f& point) const;
    Vector3f bidirectionalPathTrace(const Ray &cameraRay) const;
    // 光子发射和追踪
    void emitPhotons(int numPhotons);
    void tracePhoton(const Ray &ray, const Vector3f &power, int depth);

    // 光子收集
    Vector3f gatherPhotons(const Vector3f &hitPoint, const Vector3f &normal, float gatherRadius) const;


    std::tuple<Vector3f, Vector3f> HandleAreaLight(const AreaLight &light, const Vector3f &hitPoint, const Vector3f &N,
                                                   const Vector3f &shadowPointOrig,
                                                   const std::vector<Object *> &objects, uint32_t &index,
                                                   const Vector3f &dir, float specularExponent);

    // creating the scene (adding objects and lights)
    std::vector<Object* > objects;
    std::vector<std::unique_ptr<PointLight> > lights;

    // Compute reflection direction
    Vector3f reflect(const Vector3f &I, const Vector3f &N) const
    {
        return I - 2 * dotProduct(I, N) * N;
    }



// Compute refraction direction using Snell's law
//
// We need to handle with care the two possible situations:
//
//    - When the ray is inside the object
//
//    - When the ray is outside.
//
// If the ray is outside, you need to make cosi positive cosi = -N.I
//
// If the ray is inside, you need to invert the refractive indices and negate the normal N
    Vector3f refract(const Vector3f &I, const Vector3f &N, const float &ior) const
    {
        float cosi = clamp(-1, 1, dotProduct(I, N));
        float etai = 1, etat = ior;
        Vector3f n = N;
        if (cosi < 0) { cosi = -cosi; } else { std::swap(etai, etat); n= -N; }
        float eta = etai / etat;
        float k = 1 - eta * eta * (1 - cosi * cosi);
        return k < 0 ? 0 : eta * I + (eta * cosi - sqrtf(k)) * n;
    }



    // Compute Fresnel equation
//
// \param I is the incident view direction
//
// \param N is the normal at the intersection point
//
// \param ior is the material refractive index
//
// \param[out] kr is the amount of light reflected
    float fresnel(const Vector3f &I, const Vector3f &N, const float &ior) const
    {
        float cosi = clamp(-1, 1, dotProduct(I, N));
        float etai = 1, etat = ior;
        if (cosi > 0) {  std::swap(etai, etat); }
        // Compute sini using Snell's law
        float sint = etai / etat * sqrtf(std::max(0.f, 1 - cosi * cosi));
        // Total internal reflection
        if (sint >= 1) {
            return 1;
        }
        else {
            float cost = sqrtf(std::max(0.f, 1 - sint * sint));
            cosi = fabsf(cosi);
            float Rs = ((etat * cosi) - (etai * cost)) / ((etat * cosi) + (etai * cost));
            float Rp = ((etai * cosi) - (etat * cost)) / ((etai * cosi) + (etat * cost));
            return (Rs * Rs + Rp * Rp) / 2;
        }
        // As a consequence of the conservation of energy, transmittance is given by:
        // kt = 1 - kr;
    }
    private:
    std::vector<Photon> photons;
    int maxPhotonDepth = 5;
    int maxDepth = 5;
};