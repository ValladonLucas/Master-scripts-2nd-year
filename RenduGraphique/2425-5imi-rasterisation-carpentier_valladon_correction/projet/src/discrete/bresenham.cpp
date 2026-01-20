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


#include "lib/common/error_handling.hpp"

#include "discrete/line_discrete.hpp"
#include "bresenham_octant.hpp"

namespace cpe
{



/** Compute Bresenham algorithm in the first octant */
void bresenham_first_octant(ivec2 const& p0,ivec2 const& p1,line_discrete& line,int const octant)
{
#ifdef CORRECTION
    int const x0 = p0.x();
    int const y0 = p0.y();

    int const x1 = p1.x();
    int const y1 = p1.y();

    int const dy = y1-y0;
    int const dx = x1-x0;

    //sanity check
    ASSERT_CPE(dy>=0  , "dy must be > 0");
    ASSERT_CPE(dx>=0  , "dx must be > 0");
    ASSERT_CPE(dx>=dy , "dx must be > dy");

    // Basic Bresenham algorithm
    int y = y0;
    int erreur = -dx;
    int const m = 2*dy;

    for(int x=x0;x<=x1;++x)
    {
        ASSERT_CPE(x>=x0 && x<=x1,"Error algorithm"); //sanity check

        //add in the line structure the current position with respect to the original octant
        line.push_back( symmetry_octant_inverse(ivec2(x,y),octant) );

        erreur += m;
        if(erreur >= 0)
        {
            y++;
            erreur -= 2*dx;
        }
    }

#else
    /*************************************
    // TO DO
    /*************************************
    // Completez l'algorithme de Bresenham
    //
    // erreur <-  -dx
    // m      <- 2 dy
    // Pour tous les pixels du segment
    //   Ajouter point courant (x,y) au segment
    //
    //   Ajouter m a l'erreur
    //   Si erreur >= 0
    //      Incrementer y
    //      Enlever 2 dx a l'erreur
    //
    */
#endif

}

void bresenham(ivec2 const& p0,ivec2 const& p1,line_discrete& line)
{
#ifdef CORRECTION
    // Compute the corresponding p0,p1 in the symmetrical first octant
    int const octant = octant_number(p0,p1);

    ivec2 const p0_octant = symmetry_octant(p0,octant);
    ivec2 const p1_octant = symmetry_octant(p1,octant);

    // Compute Brensehman in the first octant
    bresenham_first_octant(p0_octant,p1_octant,line,octant);
#else
    bresenham_first_octant(p0,p1,line,0);
#endif

    // Sanity check ensuring the discrete line is correctly computed
    ASSERT_CPE(line.size()>0,"Incorrect size of line in Bresenham ( line.size()="+std::to_string(line.size())+" )");
    ASSERT_CPE(line[0]==p0,"Incorrect first point in Bresenham ( line[0]=("+to_string(line[0])+") ; p0=("+to_string(p0)+") )");
    ASSERT_CPE(line[line.size()-1]==p1,"Incorrect last point in Bresenham ( line[end]=("+to_string(line[line.size()-1])+") ; p1=("+to_string(p1)+") )");
}




}
