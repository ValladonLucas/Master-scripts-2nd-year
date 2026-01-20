/*
**    TP CPE Lyon
**    Copyright (C) 2015 Damien Rohmer
**
**    This program is free software: you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation, either version 3 of the License, or
**    (at your option) any later version.
**
**   This program is distributed in the hope that it will be useful,
**    but WITHOUT ANY WARRANTY; without even the implied warranty of
**    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**    GNU General Public License for more details.
**
**    You should have received a copy of the GNU General Public License
**    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "mesh_parametric_cloth.hpp"

#include "../lib/common/error_handling.hpp"
#include <cmath>

namespace cpe
{

void mesh_parametric_cloth::reset_cloth()
{
    int const Nu = size_u();
    int const Nv = size_v();
    for(int ku=0 ; ku<Nu ; ++ku)
    {
        for(int kv=0 ; kv<Nv ; ++kv)
        {
            vertex(ku, kv) = {ku * 1.0f / (Nu - 1), kv * 1.0f / (Nv - 1), 0.0f};
            speed(ku,kv) = vec3(0.0f,0.0f,0.0f);
        }
    }
}

void mesh_parametric_cloth::update_force(float Kw, float K, int value_wind)
{

    int const Nu = size_u();
    int const Nv = size_v();
    int const N_total = Nu*Nv;
    ASSERT_CPE(static_cast<int>(force_data.size()) == Nu*Nv , "Error of size");


    //Gravity
    static vec3 const g (0.0f,0.0f,-9.81f);
    vec3 const g_normalized = g/N_total;
    for(int ku=0 ; ku<Nu ; ++ku)
    {
        for(int kv=0 ; kv<Nv ; ++kv)
        {
            force(ku,kv) = g_normalized; //vec3(); 
        }
    }

    // Adding structural forces
    // Computing distance between two vertices
    float const L_rest = 1.0f / (Nu-1);
    float const L_shearing = std::sqrt(2.0f) * L_rest;
    float const L_bending = 2.0f * L_rest;

    // General function to compute spring forces
    auto compute_spring_force = [&](vec3 const& p1, vec3 const& p2, float K, float L_target) -> vec3 {
        vec3 const u = p1 - p2;
        float const L = norm(u);
        return K * (-L + L_target) * u / L;
    };

    for (int ku = 0; ku < Nu; ++ku) {
        for (int kv = 0; kv < Nv; ++kv) {
            vec3 const& p = vertex(ku, kv);
            vec3 f_total(0.0f, 0.0f, 0.0f);

            // Structural springs
            if (ku > 0) f_total += compute_spring_force(p, vertex(ku - 1, kv), K, L_rest);
            if (ku < Nu - 1) f_total += compute_spring_force(p, vertex(ku + 1, kv), K, L_rest);
            if (kv > 0) f_total += compute_spring_force(p, vertex(ku, kv - 1), K, L_rest);
            if (kv < Nv - 1) f_total += compute_spring_force(p, vertex(ku, kv + 1), K, L_rest);

            // Shearing springs
            if (ku < Nu - 1 && kv < Nv - 1) f_total += compute_spring_force(p, vertex(ku + 1, kv + 1), K, L_shearing);
            if (ku > 0 && kv < Nv - 1) f_total += compute_spring_force(p, vertex(ku - 1, kv + 1), K, L_shearing);
            if (ku < Nu - 1 && kv > 0) f_total += compute_spring_force(p, vertex(ku + 1, kv - 1), K, L_shearing);
            if (ku > 0 && kv > 0) f_total += compute_spring_force(p, vertex(ku - 1, kv - 1), K, L_shearing);

            // Bending springs
            if (ku < Nu - 2) f_total += compute_spring_force(p, vertex(ku + 2, kv), K, L_bending);
            if (ku > 1) f_total += compute_spring_force(p, vertex(ku - 2, kv), K, L_bending);
            if (kv < Nv - 2) f_total += compute_spring_force(p, vertex(ku, kv + 2), K, L_bending);
            if (kv > 1) f_total += compute_spring_force(p, vertex(ku, kv - 2), K, L_bending);

            force(ku, kv) += f_total;

            // Check for collision with the horizontal plane
            float const plane_height = -1.100f;
            vec3 const plane_normal(0.0f, 0.0f, 1.0f); // normale au plan
            if (p.z() <= plane_height) {
                vec3& v = speed(ku, kv);
                vec3 const v_normal = dot(v, plane_normal) * plane_normal; // projection de la vitesse sur la normale pour obtenir la vitesse normale
                vec3 const v_tangential = v - v_normal;

                // Gradually slow down the speed
                v = 0.5 * v_tangential;

                vertex(ku, kv).z() = plane_height;
            }

            // Check for collision with the sphere
            vec3 const sphere_center(0.5f, 0.05f, -1.1f);
            float const sphere_radius = 0.2f;
            vec3 const sphere_normal = normalized(p - sphere_center);
            if (norm(p - sphere_center) <= sphere_radius) {
                vec3& v = speed(ku, kv);
                vec3 const v_normal = dot(v, sphere_normal) * sphere_normal;
                vec3 const v_tangential = v - v_normal;

                // Gradually slow down the speed
                v = 0.5 * v_tangential;

                vertex(ku, kv) = sphere_center + sphere_radius * sphere_normal;
            }

            // Add wind force periodically
            float timer = std::sin(dt);
            if (timer > 0.5f && timer <0.8f) period = timer;
            else period = 0.0f; 
            // float timer = dt*0.05;
            period = timer;
            if (value_wind == 1)
            uw = vec3(1.0f, 0.0f, 0.0f); // Direction du vent
            else if (value_wind == 2)
            uw = vec3(-1.0f, 0.0f, 0.0f); // Direction du vent
            else if (value_wind == 3)
            uw = vec3(0.0f, 0.0f, 1.0f); // Direction du vent
            else if (value_wind == 4)
            uw = vec3(0.0f, 0.0f, -1.0f); // Direction du vent
            else if (value_wind == 5)
            uw = vec3(0.0f, -1.0f, 0.0f); // Direction du vent
            else
            uw = vec3(0.0f, 1.0f, 0.0f); // Direction du vent
            vec3 const wind_force = Kw * dot(uw, normal(ku, kv)) * normal(ku, kv)*period;
            force(ku, kv) += wind_force;
            dt += 1.0e-5f;
        }
    }

    
    //Fixing force at 0 for 2 vertices on the border of the cloth
    force(0,0) = vec3(0.0f,0.0f,0.0f);
    force(Nu-1,0) = vec3(0.0f,0.0f,0.0f);

}

void mesh_parametric_cloth::integration_step(float const dt)
{
    ASSERT_CPE(speed_data.size() == force_data.size(),"Incorrect size");
    ASSERT_CPE(static_cast<int>(speed_data.size()) == size_vertex(),"Incorrect size");


    int const Nu = size_u();
    int const Nv = size_v();

    static float const mu = 0.2f;

    // Euler semi-implicit integration sinon la vitesse n'est pas mise à jour et on rajoute de l'énergie dans le système.
    for(int ku=0 ; ku<Nu ; ++ku)
    {
        for(int kv=0 ; kv<Nv ; ++kv)
        {
            vec3& p = vertex(ku,kv);
            vec3& v = speed(ku,kv);
            vec3 const& f = force(ku,kv);

            v = (1-mu*dt)*v + dt*f;
            p += dt*v;
        }
    }

    //security check (throw exception if divergence is detected)
    static float const LIMIT=30.0f;
    for(int ku=0 ; ku<Nu ; ++ku)
    {
        for(int kv=0 ; kv<Nv ; ++kv)
        {
            vec3 const& p = vertex(ku,kv);

            if( norm(p) > LIMIT )
            {
                throw exception_divergence("Divergence of the system",EXCEPTION_PARAMETERS_CPE);
            }
        }
    }

}

void mesh_parametric_cloth::set_plane_xy_unit(int const size_u_param,int const size_v_param)
{
    mesh_parametric::set_plane_xy_unit(size_u_param,size_v_param);

    int const N = size_u()*size_v();
    speed_data.resize(N);
    force_data.resize(N);
}

vec3 const& mesh_parametric_cloth::speed(int const ku,int const kv) const
{
    ASSERT_CPE(ku >= 0 , "Value ku ("+std::to_string(ku)+") should be >=0 ");
    ASSERT_CPE(ku < size_u() , "Value ku ("+std::to_string(ku)+") should be < size_u ("+std::to_string(size_u())+")");
    ASSERT_CPE(kv >= 0 , "Value kv ("+std::to_string(kv)+") should be >=0 ");
    ASSERT_CPE(kv < size_v() , "Value kv ("+std::to_string(kv)+") should be < size_v ("+std::to_string(size_v())+")");

    int const offset = ku + size_u()*kv;

    ASSERT_CPE(offset < static_cast<int>(speed_data.size()),"Internal error");

    return speed_data[offset];
}

vec3& mesh_parametric_cloth::speed(int const ku,int const kv)
{
    ASSERT_CPE(ku >= 0 , "Value ku ("+std::to_string(ku)+") should be >=0 ");
    ASSERT_CPE(ku < size_u() , "Value ku ("+std::to_string(ku)+") should be < size_u ("+std::to_string(size_u())+")");
    ASSERT_CPE(kv >= 0 , "Value kv ("+std::to_string(kv)+") should be >=0 ");
    ASSERT_CPE(kv < size_v() , "Value kv ("+std::to_string(kv)+") should be < size_v ("+std::to_string(size_v())+")");

    int const offset = ku + size_u()*kv;

    ASSERT_CPE(offset < static_cast<int>(speed_data.size()),"Internal error");

    return speed_data[offset];
}

vec3 const& mesh_parametric_cloth::force(int const ku,int const kv) const
{
    ASSERT_CPE(ku >= 0 , "Value ku ("+std::to_string(ku)+") should be >=0 ");
    ASSERT_CPE(ku < size_u() , "Value ku ("+std::to_string(ku)+") should be < size_u ("+std::to_string(size_u())+")");
    ASSERT_CPE(kv >= 0 , "Value kv ("+std::to_string(kv)+") should be >=0 ");
    ASSERT_CPE(kv < size_v() , "Value kv ("+std::to_string(kv)+") should be < size_v ("+std::to_string(size_v())+")");

    int const offset = ku + size_u()*kv;

    ASSERT_CPE(offset < static_cast<int>(force_data.size()),"Internal error");

    return force_data[offset];
}

vec3& mesh_parametric_cloth::force(int const ku,int const kv)
{
    ASSERT_CPE(ku >= 0 , "Value ku ("+std::to_string(ku)+") should be >=0 ");
    ASSERT_CPE(ku < size_u() , "Value ku ("+std::to_string(ku)+") should be < size_u ("+std::to_string(size_u())+")");
    ASSERT_CPE(kv >= 0 , "Value kv ("+std::to_string(kv)+") should be >=0 ");
    ASSERT_CPE(kv < size_v() , "Value kv ("+std::to_string(kv)+") should be < size_v ("+std::to_string(size_v())+")");

    int const offset = ku + size_u()*kv;

    ASSERT_CPE(offset < static_cast<int>(force_data.size()),"Internal error");

    return force_data[offset];
}


}
