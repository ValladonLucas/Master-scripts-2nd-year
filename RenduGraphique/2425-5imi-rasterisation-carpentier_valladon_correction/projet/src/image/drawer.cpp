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
#ifdef CORRECTION
    line_discrete line;
    bresenham(p0,p1,line);

    for( ivec2 const& p : line )
        im(p) = c;

#else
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
#endif
}

void draw_line(image& im,ivec2 const& p0,ivec2 const& p1,color const& c0,color const& c1)
{
#ifdef CORRECTION
    line_discrete line;
    bresenham(p0,p1,line);

    line_interpolation_parameter alpha(line);

    int const N = line.size();
    for(int k=0 ; k<N ; ++k)
    {
        ivec2 const& p = line[k];
        float const a = alpha[k];
        color const c = (1-a)*c0 + a*c1;

        im(p) = c;
    }
#else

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
#endif
}

#ifdef CORRECTION
void draw_triangle_wireframe(image& im,
                             ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,color const& c)
{
    draw_line(im,p0,p1,c);
    draw_line(im,p1,p2,c);
    draw_line(im,p2,p0,c);
}
#else
#endif


void draw_triangle(image& im,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,color const& c)
{

#ifdef CORRECTION
    auto scanline = triangle_scanline_factory(p0,p1,p2 , c,c,c);

    for(auto const& scan : scanline)
    {
        auto const& min_max = scan.second;

        ivec2 const& pa = min_max.left.coordinate;
        ivec2 const& pb = min_max.right.coordinate;

        draw_line(im,pa,pb,c);
    }
#else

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

#endif

}

void draw_triangle(image& im,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2)
{
#ifdef CORRECTION
    auto scanline = triangle_scanline_factory(p0,p1,p2 , c0,c1,c2);

    for(auto const& scan : scanline)
    {
        auto const& min_max = scan.second;

        ivec2 const& pa = min_max.left.coordinate;
        ivec2 const& pb = min_max.right.coordinate;

        color const& ca = min_max.left.parameter;
        color const& cb = min_max.right.parameter;

        draw_line(im,pa,pb,ca,cb);
    }
#else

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

#endif
}


void draw_point(image& im,image_zbuffer& zbuffer,ivec2 const& p,float const z,color const& c)
{
    if(p.x()<0 || p.x()>=im.Nx())
        return ;
    if(p.y()<0 || p.y()>=im.Ny())
        return ;

#ifdef CORRECTION
    // Check if the point should be drawn depending on its depth
    if( z>=-1 && z<=1 && z<=zbuffer(p) )
    {
        im(p) = c;
        zbuffer(p) = z;
    }
#else
    /*************************************
    // TO DO
    /*************************************
    // Si z est compris dans [-1,1] et que z
    //   est plus faible que zbuffer(p)
    //  Alors mettre a jour la couleur et le zbuffer
    */
#endif
}


#ifdef CORRECTION
void draw_line(image& im,image_zbuffer& zbuffer,
               ivec2 const& p0,ivec2 const& p1,
               color const& c0,color const& c1,
               float const z0,float const z1)
{

    line_discrete line;
    bresenham(p0,p1,line);

    line_interpolation_parameter alpha(line);

    int const N = line.size();
    for(int k=0 ; k<N ; ++k)
    {
        ivec2 const& p = line[k];
        float const a = alpha[k];
        color const c = (1-a)*c0 + a*c1;
        float const z = (1-a)*z0 + a*z1;

        draw_point(im,zbuffer,p,z,c);
    }
}
#else
#endif



void draw_triangle(image& im,image_zbuffer& zbuffer,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2,
                   float z0,float z1,float z2)
{


#ifdef CORRECTION
    auto scanline_color = triangle_scanline_factory(p0,p1,p2 , c0,c1,c2);
    auto scanline_z     = triangle_scanline_factory(p0,p1,p2 , z0,z1,z2);

    auto it_color     = scanline_color.begin();
    auto it_color_end = scanline_color.end();
    auto it_z         = scanline_z.begin();

    for( ; it_color!=it_color_end; ++it_color,++it_z)
    {
        auto const& min_max = it_color->second;

        ivec2 const& pa = min_max.left.coordinate;
        ivec2 const& pb = min_max.right.coordinate;

        color const& ca = min_max.left.parameter;
        color const& cb = min_max.right.parameter;

        float const za = it_z->second.left.parameter;
        float const zb = it_z->second.right.parameter;

        draw_line(im,zbuffer,pa,pb,ca,cb,za,zb);

    }
#else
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
#endif

}


#ifdef CORRECTION
void draw_point(image& im,image_zbuffer& zbuffer,ivec2 const& p,float z,color const& c,vec2 const& uv,texture const& tex)
{
    if(p.x()<0 || p.x()>=im.Nx())
        return ;
    if(p.y()<0 || p.y()>=im.Ny())
        return ;


    // Check if the point should be drawn depending on its depth
    if( z>=-1 && z<=1 && z<=zbuffer(p) )
    {
        color const col_texture = tex(uv);

        im(p) = c*col_texture;
        zbuffer(p) = z;
    }
}

void draw_line(image& im,image_zbuffer& zbuffer,
               ivec2 const& p0,ivec2 const& p1,
               color const& c0,color const& c1,
               float z0,float z1,
               vec2 const& uv0,vec2 const& uv1,texture const& tex)
{
    line_discrete line;
    bresenham(p0,p1,line);

    line_interpolation_parameter alpha(line);

    int const N = line.size();
    for(int k=0 ; k<N ; ++k)
    {
        ivec2 const& p = line[k];
        float const a = alpha[k];
        color const c = (1-a)*c0 + a*c1;
        float const z = (1-a)*z0 + a*z1;
        vec2 const uv = (1-a)*uv0 + a*uv1;

        draw_point(im,zbuffer,p,z,c,uv,tex);
    }
}


void draw_triangle(image& im,image_zbuffer& zbuffer,
                   ivec2 const& p0,ivec2 const& p1,ivec2 const& p2,
                   color const& c0,color const& c1,color const& c2,
                   float z0,float z1,float z2,
                   vec2 const& uv0,vec2 const& uv1,vec2 const& uv2,texture const& tex)
{
    auto scanline_color = triangle_scanline_factory(p0,p1,p2 , c0,c1,c2);
    auto scanline_z     = triangle_scanline_factory(p0,p1,p2 , z0,z1,z2);
    auto scanline_uv    = triangle_scanline_factory(p0,p1,p2 , uv0,uv1,uv2);

    auto it_color     = scanline_color.begin();
    auto it_color_end = scanline_color.end();
    auto it_z         = scanline_z.begin();
    auto it_uv        = scanline_uv.begin();

    for( ; it_color!=it_color_end; ++it_color,++it_z,++it_uv)
    {
        auto const& min_max = it_color->second;

        ivec2 const& pa = min_max.left.coordinate;
        ivec2 const& pb = min_max.right.coordinate;

        color const& ca = min_max.left.parameter;
        color const& cb = min_max.right.parameter;

        float const za = it_z->second.left.parameter;
        float const zb = it_z->second.right.parameter;

        vec2 const& uva = it_uv->second.left.parameter;
        vec2 const& uvb = it_uv->second.right.parameter;

        draw_line(im,zbuffer,pa,pb,ca,cb,za,zb,uva,uvb,tex);

    }
}
#else
#endif


}
