#include "myWindow.hpp"

#include "myWidgetGL.hpp"
#include "../../lib/common/error_handling.hpp"
#include "ui_mainwindow.h"

#include <iostream>

myWindow::myWindow(QWidget *parent)
    :QMainWindow(parent),ui(new Ui::MainWindow)
{
    try
    {
        //Setup window layout
        ui->setupUi(this);

        //Create openGL context
        QGLFormat qglFormat;
        qglFormat.setVersion(1,2);

        //Create OpenGL Widget renderer
        glWidget=new myWidgetGL(qglFormat);

        //Add the OpenGL Widget into the layout
        ui->layout_scene->addWidget(glWidget);
    }
    catch(cpe::exception_cpe const& e)
    {
        std::cout<<std::endl<<e.report_exception()<<std::endl;
    }

    //Connect slot and signals
    connect(ui->quit,SIGNAL(clicked()),this,SLOT(action_quit()));
    connect(ui->draw,SIGNAL(clicked()),this,SLOT(action_draw()));
    connect(ui->wireframe,SIGNAL(clicked()),this,SLOT(action_wireframe()));
    connect(ui->jointIdSelector, SIGNAL(clicked()), this, SLOT(on_joint_id_changed(int)));
    connect(ui->Skeleton, SIGNAL(clicked()), this, SLOT(toggle_skeleton())); // Connect the Skeleton button
    connect(ui->Mesh, SIGNAL(clicked()), this, SLOT(toggle_mesh())); // Connect the Mesh button
    connect(ui->Timer, SIGNAL(clicked()), this, SLOT(toggleTimer())); // Connect the Timer button
    connect(ui->CylinderMesh, SIGNAL(clicked()), this, SLOT(toggle_cylinder_mesh())); // Connect the CylinderMesh button
    connect(ui->CylinderSkeleton, SIGNAL(clicked()), this, SLOT(toggle_cylinder_skeleton())); // Connect the CylinderSkeleton button
    connect(ui->TextureMonster, SIGNAL(clicked()), this, SLOT(toggle_texture_monster())); // Connect the textureMonster button
    connect(ui->GroundMesh, SIGNAL(clicked()), this, SLOT(toggle_ground_mesh())); // Connect the GroundMesh button
}

myWindow::~myWindow()
{}

void myWindow::action_quit()
{
    close();
}

void myWindow::action_draw()
{
    glWidget->change_draw_state();
}

void myWindow::action_wireframe()
{
    bool const state_wireframe=ui->wireframe->isChecked();
    glWidget->wireframe(state_wireframe);
}

void myWindow::on_joint_id_changed(int id)
{
    glWidget->set_joint_id(id);
}

void myWindow::toggle_skeleton()
{
    glWidget->set_skeleton_visibility();
}

void myWindow::toggle_mesh()
{
    glWidget->set_mesh_visibility();
}

void myWindow::toggle_cylinder_skeleton()
{
    glWidget->set_cylinder_skeleton_visibility();
}

void myWindow::toggle_cylinder_mesh()
{
    glWidget->set_cylinder_mesh_visibility();
}

void myWindow::toggle_ground_mesh()
{
    glWidget->set_ground_mesh();
}

void myWindow::toggle_texture_monster()
{
    glWidget->set_texture_monster();
}

void myWindow::toggleTimer() {
    if (isTimerPaused) {
        glWidget->resume_timer();
        ui->Timer->setText("Arrêter");
    } else {
        glWidget->pause_timer();
        ui->Timer->setText("Lancer");
    }
    isTimerPaused = !isTimerPaused;
}