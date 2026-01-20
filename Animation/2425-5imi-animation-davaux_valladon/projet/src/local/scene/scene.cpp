#include <GL/glew.h>
#include <random>
#include <functional>

#include "scene.hpp"
#include "../../lib/opengl/glutils.hpp"

#include "../../lib/perlin/perlin.hpp"
#include "../../lib/interface/camera_matrices.hpp"

#include "../interface/myWidgetGL.hpp"

#include <cmath>


#include <string>
#include <sstream>
#include "../../lib/mesh/mesh_io.hpp"

#include <QTime>



using namespace cpe;


static cpe::mesh build_ground(float const L,float const h)
{
    mesh m;
    m.add_vertex(vec3(-L, h,-L));
    m.add_vertex(vec3(-L, h, L));
    m.add_vertex(vec3( L, h, L));
    m.add_vertex(vec3( L, h,-L));

    m.add_triangle_index({0,2,1});
    m.add_triangle_index({0,3,2});

    m.fill_color(vec3(0.8,0.9,0.8));

    return m;
}


//********************************************//
// Build a skinned cylinder along z axis      //
// radius is the radius of the cylinder       // 
// length is the length of the cylinder       //
// Nu is the number of points for each circle //
// Nv is the number of points in the length   //
//********************************************//
static cpe::mesh_skinned build_cylinder(float const radius,float const length,int const Nu,int const Nv)
{
    cpe::mesh_skinned m;

/* TODO : 
 1) Add Nu*Nv points search as this point belong to the cylinder
 2) Give weights to theses points
 3) Link the points together to form an open cylinder

    Pseudocode :
    for ku in 0:Nu
        u:float <- value in the circle according to ku \in [0,2\pi[ (M_PI is defined)
        for kv in 0:Nv
            v:float <- value in the length according to kv \in [0,length]

            x:float <- x coordinate of the point in the circle in the plane Oxy = radius*cos(u)
            y:float <- y coordinate of the point in the circle in the plane Oxy = radius*sin(u)
            z:float <- z coordinate of the point along the z axis = v

            add vertice (x,y,z) to m
            
            change weights (NOT in the first questions)

    for ku in 0:Nu
        for kv in 0:Nv-1       
            k0:int <- vertex indice of the ku,kv point = Nv*ku+kv
            k1:int <- vertex indice of the next point in the same circle = Nv*((ku+1)%Nu)+kv
            k2:int <- vertex indice of the next point in the next circle = Nv*((ku+1)%Nu)+(kv+1)
            k3:int <- vertex indice of the point in the next circle = Nv*ku+(kv+1)

            add triangle indices for k0, k1, k2
            add triangle indices for k0, k2, k3
*/

    for(int ku=0;ku<Nu;++ku)
    {
        float u=2.0f*M_PI*ku/Nu;
        for(int kv=0;kv<Nv;++kv)
        {
            float v=length*kv/Nv;

            float x=radius*cos(u);
            float y=radius*sin(u);
            float z=v;

            m.add_vertex(vec3(x,y,z));
            
            vertex_weight_parameter w;

            // if(kv < Nv/2)
            // {
            //     w[0].joint_id=0;
            //     w[0].weight=1.0f;

            //     w[1].joint_id=1;
            //     w[1].weight=0.0f;
            // }
            // else
            // {
            //     w[0].joint_id=1;
            //     w[0].weight=1.0f;

            //     w[1].joint_id=2;
            //     w[1].weight=0.0f;
            // }

            // Poids pour déformation lisse
            w[0].joint_id=0;
            w[0].weight=1.0f-v/length;

            w[1].joint_id=1;
            w[1].weight=v/length;
            m.add_vertex_weight(w);
        }
    }

    for(int ku=0;ku<Nu;++ku)
    {
        for(int kv=0;kv<Nv-1;++kv)
        {
            int k0=Nv*ku+kv;
            int k1=Nv*((ku+1)%Nu)+kv;
            int k2=Nv*((ku+1)%Nu)+(kv+1);
            int k3=Nv*ku+(kv+1);

            m.add_triangle_index({k0,k1,k2});
            m.add_triangle_index({k0,k2,k3});
        }
    }

    return m;
}

void scene::fill_cylinder_animation_skeleton(int const& N)
{
    // fill the animation skeleton to bend the cylinder around joint 1
    // The cylinder is bent by rotating the joint 1 around the x axis

    for(int i=0; i<N; i++)
    {
        skeleton_geometry sk = sk_cylinder_bind_pose;
        quaternion q = quaternion(0.0f, 0.0f, 0.0f, 1.0f);
        q.set_axis_angle(vec3(1.0f, 0.0f, 0.0f), M_PI/2.0f*i/(N-1));
        sk[1].orientation = q;
        sk_cylinder_animation.push_back(sk);
    }
}

void scene::init_skeleton(int length)
{
    quaternion q(0.0f,0.0f,0.0f,1.0f);

    skeleton_joint j0 = skeleton_joint(vec3(0.0f,0.0f,0.0f),q);
    skeleton_joint j1 = skeleton_joint(vec3(0.0f,0.0f,length/2.0f),q);
    skeleton_joint j2 = skeleton_joint(vec3(0.0f,0.0f,length/2.0f),q);

    sk_cylinder_bind_pose.push_back(j0);
    sk_cylinder_bind_pose.push_back(j1);
    sk_cylinder_bind_pose.push_back(j2);

    sk_cylinder_parent_id.push_back(-1);
    sk_cylinder_parent_id.push_back(0);
    sk_cylinder_parent_id.push_back(1);
}

void scene::fill_animation_skeleton()
{
    int N = 4;
    for (int i = 0; i < N; ++i)
    {
        skeleton_geometry skeleton = sk_cylinder_bind_pose;
        quaternion q = quaternion(0.0f,0.0f,0.0f,1.0f);
        q.set_axis_angle(vec3(1.0f,0.0f,0.0f),M_PI/2.0f*i/(N-1.0f));
        skeleton[1].orientation = q;
        sk_cylinder_animation.push_back(skeleton);
    }

}


void scene::update_skin_color(int joint_id)
{
    int const N_vertex = mesh_monster.size_vertex();
    
    for (int k = 0; k < N_vertex; ++k)
    {
        auto const& weights = mesh_monster.vertex_weight(k);
        int first_joint_id = weights[0].joint_id;
        float first_weight = weights[0].weight;
        vec3 color;

        if (first_joint_id == joint_id)
        {
            color = vec3(1.0f, 0.0f, 0.0f) * first_weight; // Red intensity scaled by weight
        }
        else
        {
            color = vec3(1.0f, 1.0f, 1.0f);
        }

        mesh_monster.color(k) = color; // Apply color directly to mesh_monster
    }

    mesh_monster_opengl.update_vbo_color(mesh_monster);
}

void scene::render_skeleton()
{
    skeleton_geometry const sk_monster_global = local_to_global(sk_monster_animation(frame_index_monster,alpha_monster), sk_monster_parent_id);
    std::vector<vec3> const sk_monster_bones = extract_bones(sk_monster_global, sk_monster_parent_id);
    draw_skeleton(sk_monster_bones);
}

void scene::render_mesh()
{
    mesh_monster_opengl.draw();
}

void scene::render_cylinder_skeleton()
{
    skeleton_geometry const sk_cylinder_global = local_to_global(sk_cylinder_animation(frame_index_cylinder,alpha_cylinder), sk_cylinder_parent_id);
    std::vector<vec3> const sk_cylinder_bones = extract_bones(sk_cylinder_global, sk_cylinder_parent_id);
    draw_skeleton(sk_cylinder_bones);
}

void scene::render_cylinder_mesh()
{
    mesh_cylinder_opengl.draw();
}

void scene::pause_timer() {
    time_elapsed += timer.elapsed();
    is_paused = true;
    saved_frame_index_monster = frame_index_monster;
    saved_alpha_monster = alpha_monster;
    saved_frame_index_cylinder = frame_index_cylinder;
    saved_alpha_cylinder = alpha_cylinder;
}

void scene::resume_timer() {
    timer.start();
    is_paused = false;
}


void scene::update_time() {
    float t = (timer.elapsed() + time_elapsed) / 1000.0f;
    int const N_monster = sk_monster_animation.size();
    int const N_cylinder = sk_cylinder_animation.size();

    if (is_paused) {
        frame_index_monster = saved_frame_index_monster;
        alpha_monster = saved_alpha_monster;
        frame_index_cylinder = saved_frame_index_cylinder;
        alpha_cylinder = saved_alpha_cylinder;
    }

    else {
        frame_index_monster = int(t) % (N_monster - 1);
        alpha_monster = t - int(t);
        frame_index_cylinder = int(t) % (N_cylinder - 1);
        alpha_cylinder = t - int(t);
    }
}

void scene::switch_monster_texture() {
    if (is_white_texture) {
        texture_monster = texture_monster_colored;
    } else {
        texture_monster = texture_monster_white;
    }
    is_white_texture = !is_white_texture;
}

void scene::render_ground_mesh()
{
    mesh_ground_opengl.draw();
}

void scene::load_scene()
{

    //*****************************************//
    // Preload default structure               //
    //*****************************************//
    texture_default = load_texture_file("data/white.jpg");
    shader_mesh     = read_shader("shaders/shader_mesh.vert",
                                  "shaders/shader_mesh.frag");           PRINT_OPENGL_ERROR();
    shader_skeleton = read_shader("shaders/shader_skeleton.vert",
                                  "shaders/shader_skeleton.frag");       PRINT_OPENGL_ERROR();


    //*****************************************//
    // Build ground
    //*****************************************//
    mesh_ground = build_ground(100.0f , -25.0f);
    mesh_ground.fill_empty_field_by_default();
    mesh_ground_opengl.fill_vbo(mesh_ground);

    //*****************************************//
    // Build cylinder
    //*****************************************//

    float const length = 50.0f;
    float const radius = 4.0f;
    mesh_cylinder = build_cylinder(radius,length,40,40);
    mesh_cylinder.fill_empty_field_by_default();
    mesh_cylinder_opengl.fill_vbo(mesh_cylinder);

    //*****************************************//
    // Build skeleton
    //*****************************************//

    init_skeleton(length); 
    fill_animation_skeleton();

    timer.start();

    //*****************************************//
    // Build monster
    //*****************************************//

    mesh_monster.load("data/Monster.obj");
    mesh_monster.fill_empty_field_by_default();
    mesh_monster_opengl.fill_vbo(mesh_monster);
    sk_monster_bind_pose.load("data/Monster.skeleton");
    sk_monster_animation.load("data/Monster.animations", sk_monster_bind_pose.size());
    sk_monster_parent_id.load("data/Monster.skeleton");

    texture_monster_white = load_texture_file("data/white.jpg");
    texture_monster_colored = load_texture_file("data/Monster.png");

    texture_monster = texture_monster_white;

}


void scene::draw_scene()
{
    update_time(); // Mise à jour du temps
    setup_shader_skeleton(shader_skeleton);
    setup_shader_mesh(shader_mesh);
    
    skeleton_geometry const sk_cylinder_global = local_to_global(sk_cylinder_animation(frame_index_cylinder,alpha_cylinder), sk_cylinder_parent_id);
    std::vector<vec3> const sk_cylinder_bones = extract_bones(sk_cylinder_global, sk_cylinder_parent_id);

    skeleton_geometry const sk_cylinder_inverse_bind_pose = inversed(local_to_global(sk_cylinder_bind_pose, sk_cylinder_parent_id));
    skeleton_geometry const sk_cylinder_binded = multiply(sk_cylinder_global,sk_cylinder_inverse_bind_pose);
    mesh_cylinder.apply_skinning(sk_cylinder_binded);
    mesh_cylinder.fill_normal();
    mesh_cylinder_opengl.update_vbo_vertex(mesh_cylinder);
    mesh_cylinder_opengl.update_vbo_normal(mesh_cylinder);

    // *****************************************//
    // Update the monster mesh
    //*****************************************//

    skeleton_geometry const sk_monster_global = local_to_global(sk_monster_animation(frame_index_monster,alpha_monster), sk_monster_parent_id);
    std::vector<vec3> const sk_monster_bones = extract_bones(sk_monster_global, sk_monster_parent_id);

    skeleton_geometry const sk_monster_inverse_bind_pose = inversed(local_to_global(sk_monster_bind_pose, sk_monster_parent_id));
    skeleton_geometry const sk_monster_binded = multiply(sk_monster_global,sk_monster_inverse_bind_pose);
    mesh_monster.apply_skinning(sk_monster_binded);
    mesh_monster.fill_normal();
    mesh_monster_opengl.update_vbo_vertex(mesh_monster);
    mesh_monster_opengl.update_vbo_normal(mesh_monster);

}

void scene::bind_monster_texture() {
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_monster);
    glUniform1i(glGetUniformLocation(shader_mesh, "texture_sampler"), 0);
}

void scene::unbind_monster_texture() {
    glBindTexture(GL_TEXTURE_2D, texture_default);
}

void scene::setup_shader_mesh(GLuint const shader_id)
{
    //Setup uniform parameters
    glUseProgram(shader_id);                                                                           PRINT_OPENGL_ERROR();

    //Get cameras parameters (modelview,projection,normal).
    camera_matrices const& cam=pwidget->camera();

    //Set Uniform data to GPU
    glUniformMatrix4fv(get_uni_loc(shader_id,"camera_modelview"),1,false,cam.modelview.pointer());     PRINT_OPENGL_ERROR();
    glUniformMatrix4fv(get_uni_loc(shader_id,"camera_projection"),1,false,cam.projection.pointer());   PRINT_OPENGL_ERROR();
    glUniformMatrix4fv(get_uni_loc(shader_id,"normal_matrix"),1,false,cam.normal.pointer());           PRINT_OPENGL_ERROR();

    //load white texture
    glBindTexture(GL_TEXTURE_2D,texture_default);                                                      PRINT_OPENGL_ERROR();
    glLineWidth(1.0f);                                                                                 PRINT_OPENGL_ERROR();
}


void scene::setup_shader_skeleton(GLuint shader_id, float r , float g, float b )
{
    //Setup uniform parameters
    glUseProgram(shader_id);                                                                           PRINT_OPENGL_ERROR();

    //Get cameras parameters (modelview,projection,normal).
    camera_matrices const& cam=pwidget->camera();

    //Set Uniform data to GPU
    glUniformMatrix4fv(get_uni_loc(shader_id,"camera_modelview"),1,false,cam.modelview.pointer());     PRINT_OPENGL_ERROR();
    glUniformMatrix4fv(get_uni_loc(shader_id,"camera_projection"),1,false,cam.projection.pointer());   PRINT_OPENGL_ERROR();
    glUniform3f(get_uni_loc(shader_id,"color") , r,g,b);                                               PRINT_OPENGL_ERROR();

    //size of the lines
    glLineWidth(3.0f);                                                                                 PRINT_OPENGL_ERROR();
}

void scene::draw_skeleton(std::vector<vec3> const& positions) const
{
    // Create temporary a VBO to store data
    GLuint vbo_skeleton=0;
    glGenBuffers(1,&vbo_skeleton);                                                                     PRINT_OPENGL_ERROR();
    glBindBuffer(GL_ARRAY_BUFFER,vbo_skeleton);                                                        PRINT_OPENGL_ERROR();

    // Update data on the GPU
    glBufferData(GL_ARRAY_BUFFER , sizeof(vec3)*positions.size() , &positions[0] , GL_STATIC_DRAW);    PRINT_OPENGL_ERROR();

    // Draw data
    glEnableClientState(GL_VERTEX_ARRAY);                                                              PRINT_OPENGL_ERROR();
    glVertexPointer(3, GL_FLOAT, 0, 0);                                                                PRINT_OPENGL_ERROR();
    glDrawArrays(GL_LINES,0,positions.size());                                                         PRINT_OPENGL_ERROR();

    // Delete temporary VBO
    glDeleteBuffers(1,&vbo_skeleton);                                                                  PRINT_OPENGL_ERROR();
}

scene::scene()
    :shader_mesh(0)
{}


GLuint scene::load_texture_file(std::string const& filename)
{
    return pwidget->load_texture_file(filename);
}

void scene::set_widget(myWidgetGL* widget_param)
{
    pwidget=widget_param;
}


