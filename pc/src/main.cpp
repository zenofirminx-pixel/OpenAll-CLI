#include <QApplication>
#include <QIcon>
#include "MainWindow.h"
int main(int argc,char**argv){QApplication a(argc,argv);a.setWindowIcon(QIcon(":/branding/app-icon.png"));MainWindow w;w.show();return a.exec();}
