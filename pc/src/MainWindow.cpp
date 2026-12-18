#include "MainWindow.h"
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
MainWindow::MainWindow(){setWindowTitle("X Emulateur");resize(1280,720);setStyleSheet("QWidget{background:#0B0B12;color:white} QPushButton{background:#171724;border:1px solid #8B5CF6;border-radius:12px;padding:10px;text-align:left}");auto*c=new QWidget;auto*r=new QHBoxLayout(c);auto*s=new QVBoxLayout;s->addWidget(new QLabel("<h1>X Emulateur</h1>"));for(auto t:{"Accueil","Bibliotheque","Importer ISO/CSO","Sauvegardes","Cheats","Graphiques","Controles"})s->addWidget(new QPushButton(t));s->addStretch();auto*m=new QVBoxLayout;m->addWidget(new QLineEdit("Rechercher un jeu PSP..."));m->addWidget(new QLabel("<h2>Bibliotheque PSP</h2><p>Compatibilite elevee - Vulkan - JIT - x4/x8</p>"));m->addStretch();r->addLayout(s,1);r->addLayout(m,4);setCentralWidget(c);}
