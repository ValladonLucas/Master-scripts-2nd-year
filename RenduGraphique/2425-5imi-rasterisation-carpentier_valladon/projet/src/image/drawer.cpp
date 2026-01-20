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


#include "drawer.hpp"

#include "discrete/ivec2.hpp"
#include "discrete/line_discrete.hpp"
#include "discrete/line_interpolation_parameter.hpp"
#include "discrete/bresenham.hpp"
#include "discrete/triangle_scanline.hpp"
#include "image.hpp"
#include "image_zbuffer.hpp"
#include "color.hpp"
#include "lib/3d/vec2.hpp"
#include "texture.hpp"

namespace cpe
{

void draw_line(image& im,ivec2 const& p0,ivec2 const& p1,color const& c)
{
    /*************************************
    // TO DO
    /*************************************
    // Affichez une ligne sur l'image
    //
    // Completez une structure line_discrete a l'aide de
    //   l'algorithme de Bresenham entre p0 et p1.
    // Pour tous les pixel p du segment
    //   Affecter im(p) a la couleur c
    //
    */
   line_discrete line;
   bresenham(p0, p1, line);
   for(ivec2 const& p : line)
   im(p)=c;
}

void draw_line(image& im,ivec2 const& p0,ivec2 const& p1,color const& c0,color const& c1)
{

    /*************************************
    // TO DO
    /*************************************
    // Affichez une ligne de couleur variable entre p0 de couleur c0, et p1 de couleur c1
    //
    // Completez une structure line_discrete a l'aide de
    //   l'algorithme de Bresenham entre p0 et p1.
    // Construire une structure line_interpolation_parameter
    //   a partir de la ligne discrete
    //
    // Pour toute les pixels de la ligne a l'indice k
    //    p <- position a l'indice k
    //    alpha <- parametre d'interpolation a l'indice k
    //    Calculer couleur courante en fonction de alpha, c0, et c1
    //    Appliquer la couleur courante a im(p)
    //
    */
   line_discrete line;
   bresenham(p0,p1,line);
   line_interpolation_parameter alpha(line);

   for(int k = 0; k < line.size(); k++)
   {
    ivec2 p = line[k];
    float a = alpha[k];
    color c = (1-a)*c0 + a*c1;
    im(p) = c;
   };
}

void draw_triangle_wireframe(image& im, ivec2 const& p0, ivec2 const& p1, ivec2 const& p2, color const& c)
{
    draw_line(im,p0,p1,c);
    draw_line(im,p1,p2,c);
    draw_line(im,p2,p0,c);
}

void draw_triangle(image& im,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,color const& c)
{


    /*************************************
    // TO DO
    /*************************************
    // Affichez un triangle plein de couleur uniforme
    //
    // Definir une structure scanline sur (p0,p1,p2).
    //   le parametere peut etre definit arbitrairement.
    //   (par exemple triangle_scanline_factory(p0,p1,p2 , c,c,c); )
    //
    // Pour toutes les valeurs y du scanline
    //   pa <- position a gauche
    //   pb <- position a droite
    //   Afficher segment entre pa et pb de couleur c
    //
    */

   auto scanline = triangle_scanline_factory(p0,p1,p2,c,c,c);
    for(auto const& y : scanline)
    {
        auto const& left = y.second.left;
        auto const& right = y.second.right;

        ivec2 const& pa = left.coordinate;
        ivec2 const& pb = right.coordinate;

        draw_line(im,pa,pb,c);

    }

}

void draw_triangle(image& im,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2)
{

    /*************************************
    // TO DO
    /*************************************
    // Affichez un triangle plein de couleur uniforme
    //
    // Definir une structure scanline sur (p0,p1,p2).
    //   de parametre (c0,c1,c2)
    //
    // Pour toutes les valeurs y du scanline
    //   pa <- position a gauche
    //   pb <- position a droite
    //
    //   ca <- couleur a gauche
    //   cb <- couleur a droite
    //
    //   Afficher segment entre pa et pb
    //        avec couleur variant entre ca et cb
    //
    */

   auto scanline = triangle_scanline_factory(p0,p1,p2,c0,c1,c2);
    for(auto const& y : scanline)
    {
        auto const& left = y.second.left;
        auto const& right = y.second.right;

        ivec2 const& pa = left.coordinate;
        ivec2 const& pb = right.coordinate;

        color ca = left.parameter;
        color cb = right.parameter;

        draw_line(im, pa, pb, ca, cb);
    }



}

void draw_triangle_barycentric(image& im,image_zbuffer& zbuffer,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2)
{
    // Compute the bounding box of the triangle
    int x_min = std::min(std::min(p0.x(), p1.x()), p2.x());
    int x_max = std::max(std::max(p0.x(), p1.x()), p2.x());
    int y_min = std::min(std::min(p0.y(), p1.y()), p2.y());
    int y_max = std::max(std::max(p0.y(), p1.y()), p2.y());

    // Compute the area of the triangle
    float A = 0.5f * ((p1.x()-p0.x())*(p2.y()-p0.y()) - (p2.x()-p0.x())*(p1.y()-p0.y()));

    // For each pixel in the bounding box
    for(int x = x_min; x <= x_max; x++)
    {
        for(int y = y_min; y <= y_max; y++)
        {
            ivec2 p(x, y);

            float A1 = 0.5f * ((p1.x()-p.x())*(p2.y()-p.y()) - (p2.x()-p.x())*(p1.y()-p.y()));
            float A2 = 0.5f * ((p2.x()-p.x())*(p0.y()-p.y()) - (p0.x()-p.x())*(p2.y()-p.y()));
            float A3 = 0.5f * ((p0.x()-p.x())*(p1.y()-p.y()) - (p1.x()-p.x())*(p0.y()-p.y()));

            // Compute the barycentric coordinates
            float alpha = A1/A;
            float beta = A2/A;
            float gamma = A3/A;

            // Check if the pixel is inside the triangle
            if(alpha >= 0 && beta >= 0 && gamma >= 0)
            {
                // Draw the pixel
                color c = alpha*c0 + beta*c1 + gamma*c2;

                draw_point(im, zbuffer, p, 0.0f, c);

            }
        }
    }

}


void draw_point(image& im,image_zbuffer& zbuffer,ivec2 const& p,float const z,color const& c)
{
    if(p.x()<0 || p.x()>=im.Nx())
        return ;
    if(p.y()<0 || p.y()>=im.Ny())
        return ;

    /*************************************
    // TO DO
    /*************************************
    // Si z est compris dans [-1,1] et que z
    //   est plus faible que zbuffer(p)
    //  Alors mettre a jour la couleur et le zbuffer
    */

    if(z >= -1.0f && z <= 1.0f && z < zbuffer(p))
    {
        im(p) = c;
        zbuffer(p) = z;
    }
       
}

void draw_line(image& im, image_zbuffer& zbuffer, 
                ivec2 const& p0, ivec2 const& p1, 
                color const& c0, color const& c1,
                float z0, float z1)
{
    line_discrete line;
    bresenham(p0, p1, line);
    line_interpolation_parameter alpha(line);

    for(int k = 0; k < line.size(); k++)
    {
        ivec2 p = line[k];
        float a = alpha[k];
        color c = (1-a)*c0 + a*c1;
        float z = (1-a)*z0 + a*z1;
        draw_point(im, zbuffer, p, z, c);
    }
}

void draw_triangle(image& im,image_zbuffer& zbuffer,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2,
                   float z0,float z1,float z2)
{


    /*************************************
    // TO DO
    /*************************************
    // Construire scanline avec couleur
    // Construire scanline avec profondeur
    // Parcourir les deux scanline (utilisez les iterateurs)
    //   pa <- point gauche
    //   pb <- point droit
    //
    //   ca <- couleur a gauche
    //   cb <- couleur a droite
    //
    //   za <- profondeur a gauche
    //   zb <- profondeur a droite
    //
    //   affiche ligne entre pa et pb
    //     de couleur variant entre ca et cb
    //     de pronfondeur variant entre za et zb
    */

    auto color_scanline = triangle_scanline_factory(p0,p1,p2,c0,c1,c2);
    auto z_scanline = triangle_scanline_factory(p0,p1,p2,z0,z1,z2);
    
    auto color_it = color_scanline.begin();
    auto z_it = z_scanline.begin();
    auto color_it_end = color_scanline.end();
    auto z_it_end = z_scanline.end();

    for(;z_it!=z_it_end && color_it!=color_it_end; z_it++ , color_it++)
    {
        auto const& left = z_it->second.left;
        auto const& right = z_it->second.right;

        ivec2 const& pa = left.coordinate;
        ivec2 const& pb = right.coordinate;

        color ca = color_it->second.left.parameter;
        color cb = color_it->second.right.parameter;

        float za = left.parameter;
        float zb = right.parameter;

        draw_line(im, zbuffer, pa, pb, ca, cb, za, zb);
    }
}

void draw_triangle_barycentric(image& im,image_zbuffer& zbuffer,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2,
                   float z0,float z1,float z2)
{
    // Compute the bounding box of the triangle
    int x_min = std::min(std::min(p0.x(), p1.x()), p2.x());
    int x_max = std::max(std::max(p0.x(), p1.x()), p2.x());
    int y_min = std::min(std::min(p0.y(), p1.y()), p2.y());
    int y_max = std::max(std::max(p0.y(), p1.y()), p2.y());

    // Compute the area of the triangle
    float A = 0.5f * ((p1.x()-p0.x())*(p2.y()-p0.y()) - (p2.x()-p0.x())*(p1.y()-p0.y()));

    // For each pixel in the bounding box
    for(int x = x_min; x <= x_max; x++)
    {
        for(int y = y_min; y <= y_max; y++)
        {
            ivec2 p(x, y);

            float A1 = 0.5f * ((p1.x()-p.x())*(p2.y()-p.y()) - (p2.x()-p.x())*(p1.y()-p.y()));
            float A2 = 0.5f * ((p2.x()-p.x())*(p0.y()-p.y()) - (p0.x()-p.x())*(p2.y()-p.y()));
            float A3 = 0.5f * ((p0.x()-p.x())*(p1.y()-p.y()) - (p1.x()-p.x())*(p0.y()-p.y()));

            // Compute the barycentric coordinates
            float alpha = A1/A;
            float beta = A2/A;
            float gamma = A3/A;

            // Check if the pixel is inside the triangle
            if(alpha >= 0 && beta >= 0 && gamma >= 0)
            {
                // Compute the depth of the pixel
                float z = alpha*z0 + beta*z1 + gamma*z2;

                // Draw the pixel
                color c = alpha*c0 + beta*c1 + gamma*c2;

                draw_point(im, zbuffer, p, z, c);

            }
        }
    }

}

/*
AJOUT TEXTURES
*/

void draw_point(image& im,image_zbuffer& zbuffer,ivec2 const& p,float const z,color const& c, vec2 const& uv, texture const& tex)
{
    if(p.x()<0 || p.x()>=im.Nx())
        return ;
    if(p.y()<0 || p.y()>=im.Ny())
        return ;

    // Check if the point should be drawn based on its depth
    if(z >= -1.0f && z <= 1.0f && z < zbuffer(p))
    {
        color const texture_color = tex(uv);
        im(p) = c*texture_color;
        zbuffer(p) = z;
    }
       
}

void draw_line(image& im, image_zbuffer& zbuffer, 
                ivec2 const& p0, ivec2 const& p1, 
                color const& c0, color const& c1,
                float z0, float z1,
                vec2 const& uv0, vec2 const& uv1, texture const& tex)
{
    line_discrete line;
    bresenham(p0, p1, line);
    line_interpolation_parameter alpha(line);

    for(int k = 0; k < line.size(); k++)
    {
        ivec2 p = line[k];
        float a = alpha[k];
        color c = (1-a)*c0 + a*c1;
        float z = (1-a)*z0 + a*z1;
        vec2 uv = (1-a)*uv0 + a*uv1;
        draw_point(im, zbuffer, p, z, c, uv, tex);
    }
}

void draw_triangle(image& im,image_zbuffer& zbuffer,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2,
                   float z0,float z1,float z2,
                   vec2 const& uv0, vec2 const& uv1, vec2 const& uv2, texture const& tex)
{

    auto color_scanline = triangle_scanline_factory(p0,p1,p2,c0,c1,c2);
    auto z_scanline = triangle_scanline_factory(p0,p1,p2,z0,z1,z2);
    auto uv_scanline = triangle_scanline_factory(p0,p1,p2,uv0,uv1,uv2);
    
    auto color_it = color_scanline.begin();
    auto z_it = z_scanline.begin();
    auto color_it_end = color_scanline.end();
    auto z_it_end = z_scanline.end();
    auto uv_it = uv_scanline.begin();
    auto uv_it_end = uv_scanline.end();

    for(;z_it!=z_it_end && color_it!=color_it_end && uv_it!=uv_it_end; z_it++ , color_it++, uv_it++)
    {
        auto const& left = z_it->second.left;
        auto const& right = z_it->second.right;

        ivec2 const& pa = left.coordinate;
        ivec2 const& pb = right.coordinate;

        color ca = color_it->second.left.parameter;
        color cb = color_it->second.right.parameter;

        float za = left.parameter;
        float zb = right.parameter;

        vec2 uva = uv_it->second.left.parameter;
        vec2 uvb = uv_it->second.right.parameter;


        draw_line(im, zbuffer, pa, pb, ca, cb, za, zb, uva, uvb, tex);
    }
}

void draw_triangle_barycentric(image& im,image_zbuffer& zbuffer,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2,
                   float z0,float z1,float z2,
                   vec2 const& uv0, vec2 const& uv1, vec2 const& uv2, texture const& tex, float w0_proj,float w1_proj,float w2_proj)
{
    // Compute the bounding box of the triangle
    int x_min = std::min(std::min(p0.x(), p1.x()), p2.x());
    int x_max = std::max(std::max(p0.x(), p1.x()), p2.x());
    int y_min = std::min(std::min(p0.y(), p1.y()), p2.y());
    int y_max = std::max(std::max(p0.y(), p1.y()), p2.y());

    // Compute the area of the triangle
    float A = 0.5f * ((p1.x()-p0.x())*(p2.y()-p0.y()) - (p2.x()-p0.x())*(p1.y()-p0.y()));

    // For each pixel in the bounding box
    for(int x = x_min; x <= x_max; x++)
    {
        for(int y = y_min; y <= y_max; y++)
        {
            ivec2 p(x, y);

            float A1 = 0.5f * ((p1.x()-p.x())*(p2.y()-p.y()) - (p2.x()-p.x())*(p1.y()-p.y()));
            float A2 = 0.5f * ((p2.x()-p.x())*(p0.y()-p.y()) - (p0.x()-p.x())*(p2.y()-p.y()));
            float A3 = 0.5f * ((p0.x()-p.x())*(p1.y()-p.y()) - (p1.x()-p.x())*(p0.y()-p.y()));

            // Compute the barycentric coordinates
            float alpha = A1/A;
            float beta = A2/A;
            float gamma = A3/A;

            alpha /= w0_proj;
            beta /= w1_proj;
            gamma /= w2_proj;

            float const sum = alpha+beta+gamma;
            alpha /= sum;
            beta /= sum;
            gamma /= sum;

            // Check if the pixel is inside the triangle
            if(alpha >= 0 && beta >= 0 && gamma >= 0)
            {
                // Compute the depth of the pixel
                float z = alpha*z0 + beta*z1 + gamma*z2;

                // Draw the pixel
                color c = alpha*c0 + beta*c1 + gamma*c2;

                vec2 uv = alpha*uv0 + beta*uv1 + gamma*uv2;
                
                draw_point(im, zbuffer, p, z, c, uv, tex);

            }
        }
    }

}
}