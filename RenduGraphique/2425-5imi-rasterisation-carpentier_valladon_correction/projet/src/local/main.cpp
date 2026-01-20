
/** TP 5ETI IMI- CPE Lyon - 2015-2016 */



#include "lib/common/error_handling.hpp"

#include "discrete/bresenham.hpp"
#include "discrete/line_discrete.hpp"
#include "discrete/line_interpolation_parameter.hpp"
#include "image/image.hpp"
#include "image/drawer.hpp"
#include "discrete/triangle_scanline.hpp"
#include "image/image_zbuffer.hpp"
#include "lib/mesh/mesh.hpp"
#include "lib/mesh/mesh_io.hpp"
#include "render_engine/render_engine.hpp"
#include "lib/3d/mat4.hpp"
#include "lib/3d/mat3.hpp"
#include "image/texture.hpp"

#include <iostream>
#include <fstream>
#include <cmath>



using namespace cpe;

int main(int argc,char *argv[])
{

    std::cout<<"***********************"<<std::endl;
    std::cout<<"run "<<argv[0]<<" with "<<argc-1<<" parameters ... \n"<<std::endl;


    try
    {
#ifdef CORRECTION
        int const Nx = 600;
        int const Ny = 605;

        image im(Nx,Ny);
        image_zbuffer zbuffer(Nx,Ny);
        im.fill({1.0f,1.0f,1.0f});

        mesh m = load_mesh_file("data/dino.obj");
        texture tex; tex.load("data/dino.ppm");

        //applique potentiellement une rotation, translation
        //              (scaling possible egalement)
        m.transform_apply_rotation({0,1,0},-M_PI/4.0f);
        m.transform_apply_translation({0,0,-1.5f});

        m.fill_color({1,1,1}); //applique la couleur blanche a
                               //       l'ensemble des sommets
        m.fill_normal();       //calcul automatique des normales

        mat4 model;
        mat4 view;
        mat4 projection; projection.set_projection_perspective(60*M_PI/180.0f,1.0f,0.1f,20.0f);

        render(im,zbuffer,m,tex,model,view,projection);

        im.save("mon_image.ppm");
        zbuffer.save("zbuffer.ppm");

        m = load_mesh_file("data/plane.obj");
        m.transform_apply_scale(0.7f);
        m.transform_apply_translation({0,0.34f,-1.5f});
        m.transform_opposite_normal_orientation();
        tex.load("data/plane.ppm");
        render(im,zbuffer,m,tex,model,view,projection);
        im.save("mon_image.ppm");
        zbuffer.save("zbuffer.ppm");
#else
        int const Nx = 40;
        int const Ny = 25;

        image im(Nx,Ny);
        im.fill({1.0f,1.0f,1.0f});

        im(20,10) = color(1.0f,1.0f,0.0f);
        im(21,10) = color(1.0f,0.0f,0.0f);

        for(int k=0;k<20;++k)
            im(10+k,5) = color(k/20.0f,0.0f,1.0f-k/20.0f);


        im.save("mon_image.ppm");
#endif


    }
    catch(cpe::exception_cpe const& e)
    {


        std::cout<<"**********************************"<<std::endl;
        std::cout<<"**********************************"<<std::endl;
        std::cout<<"Exception found"<<std::endl;
        std::cout<<e.info()<<std::endl;
        std::cout<<"\nSaving backtrace in file backtrace_log.txt"<<std::endl;
        std::cout<<"**********************************"<<std::endl;
        std::cout<<"**********************************"<<std::endl;


        std::ofstream back_file("backtrace_log.txt");
        back_file<<e.info()<<std::endl;
        back_file<<e.info_backtrace();
        back_file.close();

        exit(1);
    }


    std::cout<<"Exit Main"<<std::endl;

    return 0;
}
