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

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

unsigned int VBO, VAO, EBO, shader_program_color, shader_program_texture, used_shader_program;

// Renvoi le contenu d'un fichier
std::string lit_fichier(const std::string& filename)
{
  std::ifstream ifs;
  ifs.open(filename.c_str());
  if (!ifs)
  {
    std::cout << "ERROR: FILE " << filename << " NOT FOUND" << std::endl;
  }
  return std::string((std::istreambuf_iterator<char>(ifs)),
      (std::istreambuf_iterator<char>()));
}

// Creation d'une image
void load_image(const std::string& filename, unsigned char*& image, int& w, int& h, bool& rgb)
{
  int comp;
  image = stbi_load(filename.c_str(), &w, &h, &comp, STBI_rgb_alpha);
  if(image == nullptr)
    std::cout << "ERROR: IMAGE " << filename << std::endl;

  if(comp == 3)
    rgb = true;
  else
  {
    rgb = false;
  }
}

// Creation texture et envoie sur GPU, bind la texture dans la machine d'état
void load_texture(std::string filename)
{
  unsigned int texture_id;
  unsigned char* im;
  int w;
  int h;
  bool rgb;
  load_image(filename, im, w, h, rgb);

  glGenTextures(1, &texture_id);
  glBindTexture(GL_TEXTURE_2D, texture_id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  if(rgb)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, im);
  else
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, im);
  stbi_image_free(im);
}

// Creation d'un shader
// shader_source : code GLSL
// shader_type : enum représentant le type de shader (GL_VERTEX_SHADER ou GL_FRAGMENT_SHADER)
// Renvoie l'identifiant du shader
int compile_shader(const char* shader_source, int shader_type)
{
  int success;
  char log[128];

  // TODO:
  // Créer un shader vide -> glCreateShader(GLenum)
  // Mettre le code voulu dans le shader
  //  -> glShaderSource(GLuint, 1, const GLchar * const *, NULL);
  // Compiler le shader -> glCompileShader(GLuint);

  int shader_id;
  shader_id = glCreateShader(shader_type);
  glShaderSource(shader_id, 1, &shader_source, NULL);
  glCompileShader(shader_id);

  // FIN TODO
  glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);
  if (!success)
  {
    glGetShaderInfoLog(shader_id, 128, nullptr, log);
    std::cout << "ERROR: SHADER COMPILATION FAILED\n" << log << std::endl;
  }
  return shader_id;
}

// Creation programme GPU (vertex + fragment)
// vertex_shader : Contenu du shader
// fragment_shader : Contenu du shader
// Renvoie l'identifiant du programme
int creation_programme(const std::string& vertex_shader, const std::string& fragment_shader)
{
  int success;
  char log[128];

  // TODO:
  // Récupérer le vertex et le fragment shader compilé (utilisez std::string::c_str)
  // Créer un nouveau programmme vide GPU -> glCreateProgram()
  // Lier les deux shader au programme GPU -> glAttachShader(GLuint, GLuint)
  // Lier le programme a la CG -> glGetLinkProgram()

  int shaderProgram;
  shaderProgram = glCreateProgram();
  int vertexShader = compile_shader(vertex_shader.c_str(), GL_VERTEX_SHADER);
  int fragmentShader = compile_shader(fragment_shader.c_str(), GL_FRAGMENT_SHADER);
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);
  // FIN TODO

  glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(shaderProgram, 128, NULL, log);
    std::cout << "ERROR: SHADER LINKING FAILED\n" << log << std::endl;
  }

  // TODO
  // Supprimer les deux shaders -> glDeleteShader(GLuint)
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
  // FIN TODO

  return shaderProgram;
}

// Méthode d'initialisation pour afficher un carre qui recouvre la fenêtre
void init()
{
  // TODO :
  // Lire les fichiers contenant les programmes des shaders puis les utiliser pour créer le programme
  // Créer un tableau de float contenant les sommets à afficher
  // Créer un ficher d'entier non signé contenant les indices de sommets
  // Créer un VAO -> glGenVertexArrays(GLsizei, GLuint *)
  // Créer un VBO puis un EBO -> glGenBuffers(GLsizei, GLuint *)
  // Mettre le VAO en actif dans la machine d'état -> glBindVertexArray(GLuint)
  // Remplir le VBO puis l'EBO en utilisant la machine d'état.
  //  -> glBindBuffer(GLenum, GLuint) et glBufferData(GLenum, GLsizeiptr, const GLvoid*, GL_STATIC_DRAW);
  // Specifier comment parcourir les buffers crées (utilise le dernier VBO de type GL_ARRAY_BUFFER) :
  //  -> glVertexAttribPointer(GLuint, GLint, GLenum, GLboolean, glsizei, const void*)
  //      Pour l'indice, se référer au vertex shader !
  // Activer notre tableau de vertices : glEnableVertexAttribArray(GLuint)
  //
  // Le VAO permet de ne pas répéter les étapes de lecture des buffers à chaque affichage !
  // Les VAO peuvent être obligatoires dans certains cas.

  std::string vertex_shader_color = lit_fichier("color.vs");
  std::string fragment_shader_color = lit_fichier("color.fs");
  shader_program_color = creation_programme(vertex_shader_color, fragment_shader_color);

  load_texture("squirel.png");
  std::string vertex_shader_texture = lit_fichier("texture.vs");
  std::string fragment_shader_texture = lit_fichier("texture.fs");
  shader_program_texture = creation_programme(vertex_shader_texture, fragment_shader_texture);

  float vertices[] = {
    // positions          // colors           // texture coords
    0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f, 1.0f,   1.0f, 1.0f, // top right
    0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f, 1.0f,   1.0f, 0.0f, // bottom right
   -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f, 1.0f,   0.0f, 0.0f, // bottom left
   -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f, 1.0f,   0.0f, 1.0f  // top left
  };

  unsigned int indices[] = {
    0, 1, 3, // first triangle
    1, 2, 3  // second triangle
  };

  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

  // Position attribute
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  // Color attribute
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
  // Texture attribute
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(7 * sizeof(float)));
  glEnableVertexAttribArray(2);

  // END TODO


  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // Pas nécessaire mais permet de contrôler un peu ce qui est fait...
  // Globalement tous les GlEnable...
  // Décommenter et essayer de comprendre
  //glEnable(GL_CULL_FACE);
  //glFrontFace(GL_CCW);
  //glCullFace(GL_FRONT);
  //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

// Boucle d'affichage
static void display_callback()
{
  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  // TODO :
  // Specifier le programme -> glUseProgram(GLuint)
  // Specifier le VAO à utiliser -> glBindVertexArray(GLuint)
  // Demander affichage -> glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
  glUseProgram(used_shader_program);
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
  // END TODO
  glBindVertexArray(0);
  glutSwapBuffers ();
  // Pour afficher de nouveau
  glutPostRedisplay();
}

void reload_shader_program()
{
    // Supprimer le programme GPU existant
    glDeleteProgram(shader_program_color);

    // Recharger les fichiers contenant les shaders
    std::string vertex_shader_color = lit_fichier("color.vs");
    std::string fragment_shader_color = lit_fichier("color.fs");

    // Recréer le programme GPU
    shader_program_color = creation_programme(vertex_shader_color, fragment_shader_color);

    load_texture("squirel.png");
    std::string vertex_shader_texture = lit_fichier("texture.vs");
    std::string fragment_shader_texture = lit_fichier("texture.fs");
    shader_program_texture = creation_programme(vertex_shader_texture, fragment_shader_texture);

    std::cout << "Shader program reloaded successfully." << std::endl;
}

void switch_shader_program()
{
  if(used_shader_program == shader_program_color)
    {used_shader_program = shader_program_texture;
    std::cout << "Texture shader program selected." << std::endl;}
  else
    {used_shader_program = shader_program_color;
    std::cout << "Color shader program selected." << std::endl;}
}

static void keyboard_callback(unsigned char key, int, int)
{
  switch (key)
  {
    case 'q':
    case 'Q':
    case 27:
              exit(0);

    case 'r':
    case 'R':
              reload_shader_program();

    case 's':
    case 'S':
              switch_shader_program();
  }
}

int main(int argc, char** argv)
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | MACOSX_COMPATIBILITY);
  
  glutCreateWindow("opengl");
  glutDisplayFunc(display_callback);
  glutKeyboardFunc(keyboard_callback);
  glewExperimental=true;
  glewInit();

  init();

  glutMainLoop();

  return 0;
}
