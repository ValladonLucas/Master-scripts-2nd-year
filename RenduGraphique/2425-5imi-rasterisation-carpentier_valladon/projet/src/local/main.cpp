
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

#define M_PI 3.14159265358979323846

using namespace cpe;

int main(int argc,char *argv[])
{

    std::cout<<"***********************"<<std::endl;
    std::cout<<"run "<<argv[0]<<" with "<<argc-1<<" parameters ... \n"<<std::endl;


    try
    {
        // int const Nx = 40;
        // int const Ny = 25;

        int const Nx = 600;
        int const Ny = 605;

        image im(Nx,Ny);
        im.fill({1.0f,1.0f,1.0f});

        // im(20,10) = color(1.0f,1.0f,0.0f);
        // im(21,10) = color(1.0f,0.0f,0.0f);

        // for(int k=0;k<20;++k)
        //     im(10+k,5) = color(k/20.0f,0.0f,1.0f-k/20.0f);

        // int y0 = 0;
        // int y1 = Ny;
        // for(int ky=y0; ky < y1; ++ky){
        //     float degrade = float(ky - y0) / float(y1 - y0);
        //     im(0,ky) = color(degrade,degrade,degrade);
        // }

        // line_discrete line; // creation d'une ligne discrete
        // line.push_back(ivec2(4,5)); // ajout d'une position
        // line.push_back({5,6}); // autre methode d'ajout
        // ivec2 const p(6,7);
        // line.push_back(p); // autre methode d'ajout
        // std::cout<<line<<std::endl; // affichage du contenu de la ligne

        // //premiere methode de parcours de la ligne
        // for(int k=0;k<line.size();++k)
        // std::cout<<line[k]<<" ";
        // std::cout<<std::endl;

        // //deuxieme methode de parcours de la ligne
        // for(ivec2 const& p : line)
        // std::cout<<p<<" ";
        // std::cout<<std::endl;

        // line_discrete line;
        // bresenham({5,5},{12,9},line);
        // std::cout<<line<<std::endl;

        // draw_line(im,{100,100},{500,500},color(1.0f,0.0f,0.0f));

        // Dessiner des lignes dans différents octants
        // draw_line(im, {5, 13}, {10, 20}, color(1.0f, 0.0f, 0.0f));   // Octant 1
        // draw_line(im, {5, 10}, {10, 3}, color(0.0f, 1.0f, 0.0f));  // Octant 2
        // draw_line(im, {20, 15}, {35, 20},color(0.0f, 0.0f, 1.0f)); // Octant 3
        // draw_line(im, {20, 10}, {35, 5}, color(1.0f, 0.0f, 1.0f));  // Octant 4

        // line_discrete line;
        // bresenham({5,5},{12,9},line);
        // std::cout<<line<<std::endl;
        // line_interpolation_parameter interpolation(line);
        // std::cout<<interpolation<<std::endl;

        // draw_line(im,{5,5},{30,20},color(1.0f,0.0f,0.0f),color(0.0f,0.0f,1.0f));

        // draw_triangle_wireframe(im,{5,5},{15,20},{35,12},color(1.0f,0.0f,0.0f));

        // draw_triangle_wireframe(im , {15,12},{2,17},{6,3}, {0,0,0});
        // auto scanline = triangle_scanline_factory({15,12},{2,17},{6,3},0.0f,1.0f,2.0f);
        // std::cout<<scanline<<std::endl;

        // draw_triangle_wireframe(im , {15,12},{2,17},{6,3} , {0,0,0});
        // auto scanline = triangle_scanline_factory({15,12},{2,17},{6,3},color(1,0,0),color(0,1,0),color(0,0,1));
        // std::cout<<scanline<<std::endl;

        // draw_triangle(im, {15,12},{2,17},{6,3}, color(1.0f,0.0f,0.0f));

        // draw_triangle(im, {15,12},{2,17},{6,3}, color(1.0f,0.0f,0.0f), color(0.0f,1.0f,0.0f), color(0.0f,0.0f,1.0f));

        // image_zbuffer zbuffer = image_zbuffer(Nx,Ny);
        // draw_point(im, zbuffer, {15,12}, -1.5f, color(1.0f,0.0f,0.0f));

        // image_zbuffer zbuffer = image_zbuffer(Nx,Ny);
        // draw_line(im, zbuffer,{15,12},{2,17}, color(1.0f,0.0f,0.0f), color(0.0f,1.0f,0.0f),-1.0f, 1.0f);
        // draw_line(im, zbuffer,{15,12},{2,17}, color(1.0f,0.0f,0.0f), color(0.0f,0.0f,1.0f),-1.0f, -1.0f);

        // image_zbuffer zbuffer = image_zbuffer(Nx,Ny);
        // draw_triangle(im, zbuffer, {10, 5}, {20, 15}, {5, 20}, color(1.0f,0.0f,0.0f), color(0.0f,1.0f,0.0f), color(0.0f,0.0f,1.0f), -1.0f, 1.0f, -1.0f);
        // draw_triangle(im, zbuffer, {25, 5}, {10, 20}, {10, 10}, color(0.0f,0.0f,0.0f), color(0.0f,0.0f,0.0f), color(0.0f,0.0f,0.0f), 0.0f, 0.0f, 0.0f);

        // mat4 model;
        // mat4 view;
        // mat4 projection;
        // projection.set_projection_perspective(60*M_PI/180.0f,1.0f,0.1f,20.0f);

        // image_zbuffer zbuffer = image_zbuffer(Nx,Ny);
        // render(im, zbuffer, 
        //         {-1,-1,-2}, {1,0,-2}, {0,1,-2}, 
        //         color(1.0f,0.0f,0.0f), color(0.0f,1.0f,0.0f), color(0.0f,0.0f,1.0f), 
        //         {1,0,0}, {0,1,0}, {0,0,1},  
        //         model, view, projection);


        // //chargement du fichier
            // mesh m = load_mesh_file("data/dino.obj");
            // //applique potentiellement une rotation, translation
            // // (scaling possible egalement)
            // m.transform_apply_rotation({0,1,0},-M_PI/4.0f);
            // m.transform_apply_translation({0,0,-1.5f});
            // m.fill_color({1,0,1}); //applique la couleur blanche a
            // // l'ensemble des sommets
            // m.fill_normal(); //calcul automatique des normales

            // mat4 model;
            // mat4 view;
            // mat4 projection;
            // projection.set_projection_perspective(60*M_PI/180.0f,1.0f,0.1f,20.0f);
            // image_zbuffer zbuffer = image_zbuffer(Nx,Ny);
            // render(im, zbuffer, m, model, view, projection);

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
        // model.set_translation({0,0,2.5f});
        mat4 view;
        // vec3 camera_position = vec3(0.0f, -2.0f, 1.0f); // Caméra placée à 5 unités devant l'origine
        // vec3 target_position = vec3(0.0f, 0.0f, 0.0f); // Regarde vers l'origine
        // vec3 up_direction = vec3(0.0f, 1.0f, 0.0f);    // L'axe "up" pointe vers le haut
        // view.set_projection_look_at(view, camera_position, target_position, up_direction);

        mat4 projection; projection.set_projection_perspective(60*M_PI/180.0f,1.0f,0.1f,20.0f);

        render(im,zbuffer,m,tex,model,view,projection);
        zbuffer.save("zbuffer.ppm");        

        /**
         * Q 36
         */


        m = load_mesh_file("data/plane.obj");
        m.transform_apply_scale(0.7f);
        m.transform_apply_translation({0,0.34f,-1.5f});
        m.transform_opposite_normal_orientation();
        tex.load("data/plane.ppm");
        render(im,zbuffer,m,tex,model,view,projection);
        im.save("mon_image.ppm");
        zbuffer.save("zbuffer.ppm");

        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        // draw_triangle(im, {15,12},{2,17},{6,3},{0,0,0});

        // draw_triangle(im, {5,5},{15,20},{35,12},{1.0f,0,0},{0,1.0f,0},{0,0,1.0f});
        
        // image_zbuffer z = image_zbuffer(Nx,Ny);
        // draw_point(im,z,{20,10},0.5f,{1.0f,0.0f,0.0f});
        
        // image_zbuffer z = image_zbuffer(Nx,Ny);
        // draw_segment(im,z,{5,5},{12,9},{1.0f,0.0f,0.0f},{0.0f,1.0f,0.0f},0.5f,0.8f);
        // draw_segment(im,z,{10,5},{6,8},{0.0f,0.0f,1.0f},{0.0f,1.0f,0.0f},0.3f,0.5f);

        // image_zbuffer z = image_zbuffer(Nx,Ny);
        // draw_triangle(im,z,{5,5},{5,20},{30,15},{1.0f,0.0f,0.0f},{0.0f,1.0f,0.0f},{0.0f,0.0f,1.0f},0.5f,0.8f,0.3f);
        // draw_triangle(im,z,{1,1},{6,15},{35,15},{0.0f,0.0f,1.0f},{0.0f,1.0f,0.0f},{0.0f,0.0f,1.0f},0.3f,0.5f,0.8f);

        // image_zbuffer z = image_zbuffer(Nx,Ny);

        // deux triangles entrecroisés
        // render(im,z,{-5.0f,1.0f,-10.0f},{5.0f,-3.0f,-10.0f},{1.0f,2.0f,-5.0f},{1,0,0},{0,0,1},{0,1,0},{0,0,1},{0,0,1},{0,0,1},model,view,projection);
        // render(im,z,{-2.5f,2.0f,-5.0f},{2.5f,-1.0f,-5.0f},{2.0f,-4.0f,-10.0f},{0,0,1},{1,0,0},{0,1,0},{0,0,1},{0,0,1},{0,0,1},model,view,projection);

        // render(im,z,{-3.0f,1.0f,-8.0f},{2.0f,-2.0f,-5.0f},{-1.0f,2.0f,-5.0f},{1,0,1},{1,0,1},{1,0,1},{0,0,1},{0,0,1},{0,0,1},model,view,projection);
        // render(im,z,{2.0f,2.0f,-5.0f},{4.0f,0.0f,-8.0f},{-1.0f,-2.0f,-5.0f},{0,0,1},{1,0,0},{0,1,0},{0,0,1},{0,0,1},{0,0,1},model,view,projection);


        // render(im,z,{-2.0f,2.5f,-5.0f},{3.0f,0.0f,-8.0f},{-1.0f,-2.0f,-5.0f},{0,0,1},{1,0,0},{0,1,0},{0,0,1},{0,0,1},{0,0,1},model,view,projection);

        // //chargement du fichier
        // mesh m = load_mesh_file("data/dino.obj");
        // //applique potentiellement une rotation, translation
        // //(scaling possible egalement)
        // m.transform_apply_rotation({0,1,0},-M_PI/4.0f);
        // m.transform_apply_translation({0,0,-1.5f});
        // m.fill_color({1,0,1}); //applique la couleur blanche a
        //                        //l'ensemble des sommets
        // m.fill_normal();       //calcul automatique des normales

        // image_zbuffer z = image_zbuffer(Nx,Ny);

        // mat4 model;       //identity matrix
        // mat4 view;        //identity matrix
        // mat4 projection;  
        // projection.set_projection_perspective(60*M_PI/180.0f,1.0f,0.1f,20.0f);

        // render(im,z,m,model,view,projection);

        
        im.save("mon_image.ppm");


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
