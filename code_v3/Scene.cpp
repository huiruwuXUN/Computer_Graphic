//
// Created by Göksu Güvendiren on 2019-05-14.
//

#include <algorithm>
#include <cmath>
#include "Scene.hpp"
#include "Material.hpp"
#include "global.hpp" 
#include "Vector.hpp"

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

void Scene::buildBVH() {
    printf(" - Generating BVH...\n\n");
    this->bvh = new BVHAccel(objects, 1, BVHAccel::SplitMethod::NAIVE);
}

Intersection Scene::intersect(const Ray &ray) const
{
    return this->bvh->Intersect(ray);
}

void Scene::initFog() const {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_FOG); 

    glFogi(GL_FOG_MODE, GL_EXP); 
    GLfloat fogColorArray[4] = {fogColor.x, fogColor.y, fogColor.z, 1.0f};
    glFogfv(GL_FOG_COLOR, fogColorArray); 
    glFogf(GL_FOG_DENSITY, fogDensity); 
    glHint(GL_FOG_HINT, GL_NICEST); 
}
Vector3f  Scene::sampleLight(Intersection &pos, float &pdf) const
{
    float emit_area_sum = 0;
    for (uint32_t k = 0; k < objects.size(); ++k) {
        if (objects[k]->hasEmit()){
            pos.happened=true;  // area light that has emission exists
            emit_area_sum += objects[k]->getArea();
        }
    }
    float p = get_random_float() * emit_area_sum;
    emit_area_sum = 0;
    for (uint32_t k = 0; k < objects.size(); ++k) {
        if (objects[k]->hasEmit()){
            emit_area_sum += objects[k]->getArea();
            if (p <= emit_area_sum){
                objects[k]->Sample(pos, pdf);
                break;
            }
        }
    }
    return Vector3f(0); // 如果没有找到发光物体，返回零向量
}

Vector3f Scene::scattering(const Vector3f dir, const double dir_weight) const {
    float theta = get_random_float();
    float omega = get_random_float();
    theta *= 2 * M_PI;
    omega *= 2 * M_PI;
    Vector3f pdf(cos(theta), sin(theta), cos(theta) * tan(omega));
    pdf = pdf.normalized();
    return (pdf + dir_weight * dir).normalized();
}

Vector3f Scene::Sample_p(const Vector3f& wo, float g)const {
    float cosTheta;
    float u = get_random_float();

    if (std::abs(g) < 1e-3) {
        cosTheta = 1 - 2 * u;
    } else {
        float sqrTerm = (1 - g * g) / (1 - g + 2 * g * u);
        cosTheta = (1 + g * g - sqrTerm * sqrTerm) / (2 * g);
    }

    float sinTheta = std::sqrt(std::max(0.0f, 1.0f - cosTheta * cosTheta));
    float phi = 2 * M_PI * get_random_float();

    // 构建正交基
    Vector3f v1, v2;
    CoordinateSystem(wo, &v1, &v2);
    
    // 计算散射方向
    return SphericalDirection(sinTheta, cosTheta, phi, v1, v2, -wo);
}
void Scene::CoordinateSystem(const Vector3f& v, Vector3f* v1, Vector3f* v2)const {
    if (std::abs(v.x) > std::abs(v.y))
        *v1 = Vector3f(-v.z, 0, v.x).normalized();
    else
        *v1 = Vector3f(0, v.z, -v.y).normalized();
    *v2 = Vector3f::cross(v, *v1);
}
 Vector3f Scene::SphericalDirection(float sinTheta, float cosTheta, float phi, const Vector3f& v1, const Vector3f& v2, const Vector3f& v3)const {
    return Vector3f::add(Vector3f::add(Vector3f::scale(v1, sinTheta * std::cos(phi)), Vector3f::scale(v2, sinTheta * std::sin(phi))), Vector3f::scale(v3, cosTheta));
}






// Implementation of Path Tracing
Vector3f Scene::castRay(const Ray &ray, int depth) const
{

    Vector3f hitColor = Vector3f(0);
    auto inter = intersect(ray);
    if (!inter.happened)return backgroundColor;

    Vector3f hitPoint = inter.coords;             
    Vector3f N = inter.normal;                    
    Vector2f st = inter.tcoords;                  
    Vector3f dir = ray.direction; 

    

    //Use Path Sampling            

//     Vector3f currentPoint = ray.origin;
//     Vector3f lightDirection = normalize(ray.direction);
//     Vector3f volumetricColor = Vector3f(0.5, 0.5, 1.0); 
//     float stepSize = 0.5f; // 沿光线路径的采样步长
//     float scatteringCoefficient = 0.2f; // 散射系数
//     float absorptionCoefficient = 0.1f; // 吸收系数
//     Vector3f accumulatedLight = Vector3f(0); 

//     // 沿光线路径采样体积散射
//     for (float t = 0; t < inter.tnear; t += stepSize) {
//         float decay = exp(-(scatteringCoefficient + absorptionCoefficient) * t);
//         for (const auto& light : get_lights()) {
//             Vector3f lightDir = normalize(light->position - currentPoint);
//             Ray shadowRay(currentPoint, lightDir);
//             if (!intersect(shadowRay).happened) {
//                 Vector3f lightContribution = light->intensity * decay * scatteringCoefficient * stepSize;
//                 accumulatedLight += lightContribution* volumetricColor;
//             }
//         }
//         currentPoint += lightDirection * stepSize;
//    }
    if (inter.material->m_type == EMIT) {
        return inter.material->m_emission;
    }
     // Use other two method
    bool enableScattering = true;
    double scatteringDistance = 1000.0;
    double sigma = 0.2;//scatteringCoefficient
    double dir_weight = 5;
    double kappa = 0.5;//absorptionCoefficient
    double RussianRoulette = 0.8;
    float g = 0.3; // Henyey-Greenstein phase function asymmetry factor

    double d = inter.tnear;
    double s = scatteringDistance;
    if (enableScattering && d > s) {
        Vector3f wi = Sample_p(dir, g); //Use Henyey-Greenstein method
        //Vector3f wi = scattering(dir, dir_weight);//use scattering method
        Ray new_ray(ray.origin + dir * s, wi);
        Intersection isect_o = intersect(new_ray);
        if (isect_o.happened && !isect_o.material->hasEmission()) {
            Vector3f L_indir = castRay(new_ray, depth + 1) * (sigma / kappa) / RussianRoulette;
            return L_indir;
        }
    }

   
 

if (inter.material->m_type == DIFFUSE || TASK_N<3) {
        Vector3f lightAmt = 0, specularColor = 0;

        // sample area light
        int light_sample=4;
        Vector3f l_color = Vector3f(0);

         for (int i = 0; i < light_sample && TASK_N >= 5; ++i) {
            Intersection lightInter;
            float pdf_light = 4.0f;
            sampleLight(lightInter, pdf_light);  // sample a point on the area light
            // TODO: task 5 soft shadow
            // Calculate direction and distance to the sampled light point
            Vector3f lightDir = lightInter.coords - hitPoint;
            float lightDist = lightDir.norm();
            lightDir = normalize(lightDir);
        

            // Cast a shadow ray towards the sampled light point
            Ray shadowRay(hitPoint, lightDir);
            Intersection shadowInteraction = this->intersect(shadowRay);
            Vector3f emit = lightInter.material->getEmission();
            float LdotN = std::max(0.0f, dotProduct(lightDir, N));

            // Check if the shadow ray hits any object before reaching the light source
            if (shadowInteraction.tnear - lightDist > -EPSILON)
            {

            l_color += inter.obj->evalDiffuseColor(st) *
                                        emit *
                                        inter.material->eval(lightDir,lightDir, N) *
                                        LdotN / (lightDist * lightDist * pdf_light); 
            }           
            
        }
        l_color.x /= float(light_sample);
        l_color.y /= float(light_sample);
        l_color.z /= float(light_sample);
           
        
    //TODO: task 1.3 Basic shading    
    Vector3f shadowPointOrig = (dotProduct(dir, N) < 0) ?
                                hitPoint + N * EPSILON :
                                hitPoint - N * EPSILON;

     // Process each light source
    for (uint32_t i = 0; i < get_lights().size(); ++i)
    {
        // Calculate the direction of the light ray from the hitpoint to the light source
        Vector3f lightDir = get_lights()[i]->position - hitPoint;
        lightDir = normalize(lightDir);

        // Calculate the intensity of the diffuse reflection
        float LdotN = std::max(0.0f, dotProduct(lightDir, N));
        // Check if the point is in shadow
        bool inShadow = bvh->Intersect(Ray(shadowPointOrig, lightDir)).happened;
        // If not , add the light's diffuse contribution
        lightAmt += (1 - inShadow) * get_lights()[i]->intensity * LdotN;
        // Calculate the intensity of the specular reflection
        Vector3f reflectionDirection = reflect(-lightDir, N);
        specularColor += powf(std::max(0.0f, -dotProduct(reflectionDirection, dir)),
                                inter.material->specularExponent) * get_lights()[i]->intensity;
        
    }

    //Calculate the final color based on the Phong model
    hitColor = lightAmt * (inter.obj->evalDiffuseColor(st) * inter.material->Kd + specularColor * inter.material->Ks)+l_color ;

    
        


     } 
     else if (inter.material->m_type == GLASS && TASK_N>=3) {
        

        // TODO: task 3 glass material
        
        const int maxDepth = 4;
         
        if (depth > maxDepth) {
            return Vector3f(0); // return black
        }
    
        float Kr = fresnel(dir, N, inter.material->ior);

        //Calculate reflect direction
        Vector3f reflectionDir = reflect(dir, N).normalized();
        Vector3f reflectionRayOrig = (dotProduct(reflectionDir, N) < 0) ?
                                             hitPoint - N * EPSILON :
                                             hitPoint + N * EPSILON;
        Vector3f reflectionColor = castRay(Ray(reflectionRayOrig, reflectionDir), depth + 1);


        // Calculate refract direction
        Vector3f refractionDir = refract(dir, N, inter.material->ior).normalized();
        Vector3f refractionRayOrig = (dotProduct(refractionDir, N) < 0) ?
                                             hitPoint - N * EPSILON :
                                             hitPoint + N * EPSILON;

        Vector3f refractionColor = castRay(Ray(refractionRayOrig, refractionDir), depth + 1);
                                     
        // Use the Fresnel formula
        hitColor = reflectionColor * Kr + refractionColor * (1 - Kr);


     }
      // 添加雾效果
    // float fogFactor = exp(-fogDensity * inter.tnear);
    // hitColor = hitColor + fogColor * (1.0f - fogFactor);


      //return hitColor+accumulatedLight; //Use path sampling
       return hitColor; //Use other two method
 }

