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
    connect(ui->RestartButton,SIGNAL(clicked()),this,SLOT(toggleTimer()));
    connect(ui->buttonVent, &QScrollBar::valueChanged, this, &myWindow::toggleWind);
    connect(ui->buttonRaideur, &QScrollBar::valueChanged, this, &myWindow::toggleRaideur);
    connect(ui->buttonTemps, &QScrollBar::valueChanged, this, &myWindow::toggleTemps);
    connect(ui->buttonDirection, QOverload<int>::of(&QSpinBox::valueChanged), this, &myWindow::toggleDirection);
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

void myWindow::toggleTimer() {
    glWidget->restart_timer();
}

void myWindow::toggleWind(int id)
{
    glWidget->set_wind_value(id);
}

void myWindow::toggleRaideur(int id)
{
    glWidget->set_raideur_value(id);
}

void myWindow::toggleDirection(int id)
{
    glWidget->set_direction_value(id);
}

void myWindow::toggleTemps(int id)
{
    glWidget->set_temps_value(id);
}