#pragma once

#ifndef MY_WINDOW_HPP
#define MY_WINDOW_HPP


#include <QMainWindow>


//forward declaration
namespace Ui
{
class MainWindow;
}
class myWidgetGL;

/** Declaration of the Window class */
class myWindow: public QMainWindow
{
    Q_OBJECT

public:

    myWindow(QWidget *parent=NULL);
    ~myWindow();


private slots:

    /** Quit the application */
    void action_quit();
    /** Enable the drawing of the meshes */
    void action_draw();
    /** Set the Wireframe mode for the meshes */
    void action_wireframe();
    void on_joint_id_changed(int id);
    void toggle_skeleton();
    void toggle_mesh();
    void toggle_cylinder_mesh();
    void toggle_cylinder_skeleton();
    void toggleTimer();
    void toggle_texture_monster();
    void toggle_ground_mesh();

private:

    /** Layout for the Window */
    Ui::MainWindow *ui;
    /** The OpenGL Widget */
    myWidgetGL *glWidget;

    bool skeleton_visible;
    bool mesh_visible;
    bool cylinder_mesh_visible;
    bool cylinder_skeleton_visible;
    bool ground_mesh_visible;

    bool isTimerPaused = false;
};

#endif
