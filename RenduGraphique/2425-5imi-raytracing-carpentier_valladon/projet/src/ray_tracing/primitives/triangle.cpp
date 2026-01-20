#include "triangle.hpp"
#include "intersection_data.hpp"
#include "../scene/ray.hpp"

#include <cmath>

namespace cpe
{

bool triangle::intersect(ray const& ray_param, intersection_data& intersection) const
{
    vec3 const& u = ray_param.u();
    vec3 const& n = normal_data;
    vec3 const& internal_x0 = A;

    vec3 const& xs = ray_param.p0(); 

    if(fabs(dot(u, n)) < 1e-8f)
    {
        return false; // Ray is parallel to the triangle
    }

    float t = dot(internal_x0 - xs, n) / dot(u, n);

    // Check if the intersection is in front of the ray origin
    if (t < 0)
    {
        return false; // Intersection is behind the ray origin
    }

    // Compute the intersection point
    vec3 intersection_point = xs + t * u;

    // Barycentric coordinates to check if the point is inside the triangle
    vec3 v0 = B - A;
    vec3 v1 = C - A;
    vec3 v2 = intersection_point - A;

    float d00 = dot(v0, v0);
    float d01 = dot(v0, v1);
    float d11 = dot(v1, v1);
    float d20 = dot(v2, v0);
    float d21 = dot(v2, v1);

    float denom = d00 * d11 - d01 * d01;
    float v = (d11 * d20 - d01 * d21) / denom;
    float w = (d00 * d21 - d01 * d20) / denom;
    float u_barycentric = 1.0f - v - w;

    if (v >= 0 && w >= 0 && u_barycentric >= 0)
    {
        // The intersection point is inside the triangle
        intersection.set(intersection_point, normal_data, t);
        return true;
    }

    return false; // The intersection point is outside the triangle
}

}