#include <iostream>
#include <fstream>

#define GLEW_STATIC 1
#include <GL/glew.h>

#if defined(__APPLE__)
#include <OpenGL/gl3.h>
#define __gl_h_
#include <GLUT/glut.h>
#define MACOSX_COMPATIBILITY GLUT_3_2_CORE_PROFILE
#else
#include <GL/glut.h>
#define MACOSX_COMPATIBILITY 0
#endif
#include "glhelper.h"
#include "mesh.h"
#include "camera.h"
#include <chrono>

GLuint VAO;
GLuint n_elements;

// camera
Camera cam;

// Current program id
GLuint current_program_id = 0;

// Vector of programs
std::vector<GLuint> programs;

// Start time
std::chrono::time_point<std::chrono::high_resolution_clock>  t_start;

void init()
{
    glClearColor(0.1, 0.1, 0.1, 0);
    glEnable(GL_DEPTH_TEST);

    programs.push_back(glhelper::create_program_from_file("shaders/basic.vert", "shaders/basic.frag", "shaders/basic.geom"));
    programs.push_back(glhelper::create_program_from_file("shaders/squirel.vert", "shaders/squirel.frag"));
    programs.push_back(glhelper::create_program_from_file("shaders/squirel_eclat.vert", "shaders/squirel_eclat.frag", "shaders/squirel_eclat.geom"));
    programs.push_back(glhelper::create_program_from_file("shaders/squirel_norm_vector.vert", "shaders/squirel_norm_vector.frag", "shaders/squirel_norm_vector.geom"));
    programs.push_back(glhelper::create_program_from_file("shaders/squirel_norm.vert", "shaders/squirel_norm.frag", "shaders/squirel_norm.geom"));
    programs.push_back(glhelper::create_program_from_file("shaders/squirel_gonfle.vert", "shaders/squirel_gonfle.frag", "shaders/squirel_gonfle.geom"));

    Mesh m = Mesh::load_from_file("data/Frankie/Frankie.obj");
    m.compute_normales();
    n_elements= m.size_element();
    VAO = m.load_to_gpu();

    glhelper::load_texture("data/Frankie/flyingsquirrel_skin_col.png");

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    t_start = std::chrono::high_resolution_clock::now();

}

void set_uniform_mvp(GLuint program)
{
  GLint mvp_id = glGetUniformLocation(program, "MVP");
  GLint current_prog_id;
  glGetIntegerv(GL_CURRENT_PROGRAM, &current_prog_id);
  glUseProgram(program);
  if (mvp_id != -1)
  {
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 mvp = cam.projection()*cam.view()*model;
    glUniformMatrix4fv(mvp_id, 1, GL_FALSE, &mvp[0][0]);
  }
  glUseProgram(current_prog_id);
}

void set_uniform_time(GLuint program)
{
  GLint time_id = glGetUniformLocation(program, "time");
  GLint current_prog_id;
  glGetIntegerv(GL_CURRENT_PROGRAM, &current_prog_id);
  glUseProgram(program);
  if (time_id != -1)
  {
    auto t_now = std::chrono::high_resolution_clock::now();
    glUniform1f(time_id, std::chrono::duration_cast<std::chrono::duration<float>>(t_now - t_start).count());
  }
  glUseProgram(current_prog_id);
}

static void display_callback()
{

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(programs[current_program_id]);
    glBindVertexArray(VAO);
    set_uniform_mvp(programs[current_program_id]);
    set_uniform_time(programs[current_program_id]);

    glDrawElements(GL_TRIANGLES, n_elements, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glutSwapBuffers ();
}

static void switch_program()
{
  current_program_id = (current_program_id + 1) % programs.size();
  std::cout << "Current program id: " << current_program_id << std::endl;
  glUseProgram(programs[current_program_id]);
}

static void keyboard_callback(unsigned char key, int, int)
{
  switch (key)
  {
    case 'p':
      glhelper::print_screen(cam.width(), cam.height());
      break;
    case 'q':
    case 'Q':
    case 27:
      exit(0);
    case 's':
      switch_program();
  }
  glutPostRedisplay();
}

static void reshape_callback(int width, int height)
{
  cam.common_reshape(width,height);

  glViewport(0,0, width, height);
  glutPostRedisplay();
}
static void mouse_callback (int button, int action, int x, int y)
{
  cam.common_mouse(button, action, x, y);
  glutPostRedisplay();
}

static void motion_callback(int x, int y)
{
  cam.common_motion(x, y);
  glutPostRedisplay();
}

static void timer_callback(int)
{
  glutTimerFunc(25, timer_callback, 0);
  glutPostRedisplay();
}
int main(int argc, char** argv)
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | MACOSX_COMPATIBILITY);
  glutInitWindowSize(cam.height(), cam.width());
  glutCreateWindow("opengl");
  glutDisplayFunc(display_callback);
  glutMotionFunc(motion_callback);
  glutMouseFunc(mouse_callback);
  glutKeyboardFunc(keyboard_callback);
  glutReshapeFunc(reshape_callback);
  glutTimerFunc(25, timer_callback, 0);

  glewExperimental=true;
  glewInit();

  int major, minor;
  glGetIntegerv(GL_MAJOR_VERSION, &major);
  glGetIntegerv(GL_MINOR_VERSION, &minor);
  std::cout << "OpenGL Version: " << major <<"."<< minor << std::endl;

  init();
  //Position camera pour culling
  std::cout << "Camera at : " << glm::to_string(cam.position()) << std::endl;
  glutMainLoop();

  return 0;
}
