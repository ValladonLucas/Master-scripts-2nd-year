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

#pragma once

#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "primitive_basic.hpp"
#include "lib/3d/vec3.hpp"
#include "math.h"

namespace cpe
{

class triangle : public primitive_basic
{
public:
    triangle(vec3 const& p0, vec3 const& p1, vec3 const& p2)
        : A(p0), B(p1), C(p2)
    {
        normal_data = cross((B - A), (C - A)) / sqrt(dot(cross((B - A), (C - A)), cross((B - A), (C - A))));
    }

    /** Normal of the triangle */
    vec3 const& normal() const { return normal_data; }

    /** Intersection computation with a ray */
    bool intersect(ray const& ray_param, intersection_data& intersection) const override;

private:
    /** Points defining the triangle */
    vec3 A;
    vec3 B;
    vec3 C;
    /** Normal of the triangle */
    vec3 normal_data;
};

}

#endif // TRIANGLE_HPP