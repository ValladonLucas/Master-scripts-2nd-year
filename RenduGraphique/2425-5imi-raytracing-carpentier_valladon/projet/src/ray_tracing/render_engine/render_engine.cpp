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

#include "render_engine.hpp"

#include "image/image.hpp"
#include "ray_tracing/scene/scene_parameter.hpp"
#include "ray_tracing/scene/ray.hpp"
#include "ray_tracing/primitives/intersection_data.hpp"
#include "ray_tracing/scene/anti_aliasing_table.hpp"

#include <cmath>

namespace cpe
{


void render(image& im,scene_parameter const& scene)
{
    // **************************************************************************** //
    //
    // Current Algorithm:
    //
    // For all pixels of the image
    //    Generate ray from the camera toward in the direction of the current pixel
    //    Compute associated color (ray tracing algorithm)
    //    Set the color to the current pixel
    //
    // **************************************************************************** //

    camera const& cam = scene.get_camera();

    int const Nx = im.Nx();
    int const Ny = im.Ny();

    // loop over all the pixels of the image
    for(int kx=0 ; kx<Nx ; ++kx)
    {
        float const u = static_cast<float>(kx)/(Nx-1);
        for(int ky=0 ; ky<Ny ; ++ky)
        {
            float const v = static_cast<float>(ky)/(Ny-1);

            int const N_sample = 5;
            anti_aliasing_table aa(N_sample);
            color pixel_color(0.0f, 0.0f, 0.0f); // Initialize pixel color

            //init value = 0
            for(int dx=0 ; dx<N_sample ; ++dx)
            {
                for(int dy=0 ; dy<N_sample ; ++dy)
                {
                    float const du = aa.displacement(dx)/(Nx-1); //Nx is the size in pixel in x direction
                    float const dv = aa.displacement(dy)/(Ny-1); //Ny is the size in pixel in y direction

                    float const w = aa.weight(dx,dy);

                    ray const r = ray_generator(cam, u+du, v+dv);
                    color const c = ray_trace(r,scene);

                    pixel_color += w* c;
                }
            }
            im({kx, ky}) = pixel_color;
        }
    }

}


ray ray_generator(camera const& cam,float const u,float const v)
{
    // position of the sample on the screen in 3D
    vec3 const p_screen = screen_position(cam,u,v);

    // vector "camera center" to "screen position"
    vec3 const d = p_screen-cam.center();

    // compute the ray
    ray const r(cam.center(),d);

    return r;
}

color ray_trace(ray const& r,scene_parameter const& scene, int n)
{
    // ********************************************* //
    // ********************************************* //
    //
    // TO DO: Calculer la couleur associee a un rayon dans la scene 3D
    //
    // ********************************************* //
    // ********************************************* //
    //Le code suivant affecte la couleur de base de la premiere intersection trouvee
    //Ce code ne gere pas les reflections.

    if (n==0)
        return color(0,0,0);

    intersection_data intersection; //current intersection
    int intersected_primitive;  //current index of intersected primitive
    bool const is_intersection = compute_intersection(r,scene,intersection,intersected_primitive);

    if(is_intersection) //if the ray intersects a primitive
    {
        /**
         * Sortie en niveau de gris en fonction de la profondeur
         */
        // float znear = 0.0f;
        // float zfar = 8.0f;
        // float z = intersection.position.z();
        // float t = 1-(z-znear)/(zfar-znear);
        // return color(t,t,t);

        /**
         * Sortie en couleur en fonction de la normale
         */
        // vec3 const& n = intersection.normal;
        // return color(0.5f*(n.x()+1.0f),0.5f*(n.y()+1.0f),0.5f*(n.z()+1.0f));

        material const& mat = scene.get_material(intersected_primitive);
        color illumination = compute_illumination(mat,intersection,scene);
        float const attenuation = 0.2f;

        if (mat.reflection() > 0.0f)
        {
            ray reflected_ray = ray(intersection.position, reflected(r, intersection.normal).u()); // On initialise le point de départ au niveau de l'intersection et on donne la direction du rayon réfléchi
            float const epsilon = 1e-3f;
            reflected_ray.offset(epsilon);
            color reflected_color = ray_trace(reflected_ray, scene, n-1);
            illumination += mat.reflection() * reflected_color * attenuation;
        }
        return illumination;
    }
    else
        return color(0,0,0); //no intersection
}


bool compute_intersection(ray const& r,
                          scene_parameter const& scene,
                          intersection_data& intersection,
                          int& index_intersected_primitive)
{
    // ********************************************* //
    // ********************************************* //
    //
    // TO DO: Calculer l'intersection valide la plus proche
    //        Doit retourner vrai/faux si une intersection est trouvee ou non
    //        Doit mettre a jour intersection et index_intersected_primitive avec l'intersection la plus proche
    //
    // ********************************************* //
    // ********************************************* //

    //Le code suivant renvoie la premiere intersection valide que l'on trouve dans l'ordre de stockage du vecteur
    //Ce code est a modifier afin de trouver la 1ere intersection dans l'espace 3D le long du rayon.

    int const N_primitive = scene.size_primitive();
    bool found_intersection = false;
    intersection_data current_inter;

    for (int k = 0; k < N_primitive; k++)
    {
        primitive_basic const& primitive = scene.get_primitive(k);
        bool const is_intersection = primitive.intersect(r,current_inter);
        if(is_intersection)
        {
            if (!found_intersection || intersection.relative > current_inter.relative)
            {
                intersection = current_inter;
                index_intersected_primitive = k;
            }
            found_intersection = true;
        }
    }
    return found_intersection;
}


bool is_in_shadow(vec3 const& p,vec3 const& p_light, scene_parameter const& scene)
{
    // ********************************************* //
    //
    // TO DO: Calculer si le point p est dans l'ombre de la lumiere situee en p_light
    //
    // ********************************************* //

    float const dist = norm(p_light-p);

    ray r(p,p_light-p);
    float const epsilon = 1e-3f;
    r.offset(epsilon);

    intersection_data intersection;
    int index_intersected_primitive;

    bool const is_intersection = compute_intersection(r,scene,intersection,index_intersected_primitive);
    if(is_intersection)
    {
        float const dist_intersection = norm(intersection.position-p);
        if(dist_intersection < dist)
            return true;
    }

    return false;

}



color compute_illumination(material const& mat,intersection_data const& intersection,scene_parameter const& scene)
{
    // ********************************************* //
    //
    // TO DO: Mettre en place le calcul d'illumination correct
    //
    //   Pour toutes les lumieres
    //     Si point dans l'ombre
    //       Ajouter a couleur courante une faible part de la couleur du materiau
    //          ex. c += mat.color_object()/10.0f;
    //     Sinon
    //       Calculer illumination au point courant en fonction de la position
    //          de la lumiere et de la camera
    //       Ajouter a couleur courante la contribution suivante:
    //           puissance de la lumiere (L.power)
    //         X couleur de la lumiere (L.c)
    //         X valeur de l'illumination
    //
    // ********************************************* //

    color c = color(0.0f,0.0f,0.0f);

    vec3 const& p0 = intersection.position;

    int const N_light = scene.size_light();
    for(int k=0; k<N_light ; ++k)
    {
        light const& L = scene.get_light(k);
        bool const shadow = is_in_shadow(p0,L.p,scene);
        if(shadow==true)
            c += mat.color_object()/10.0f;
        else
        {
            color const c_light = L.c;
            color const c_illumination = compute_shading(mat.shading(),mat.color_object(),p0,L.p,intersection.normal,scene.get_camera().center());
            c += L.power*c_light*c_illumination;
        }
    }

    return c;


}





}


