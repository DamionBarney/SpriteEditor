/// ---------------------------------------------------------------------------------
/// @author   Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version  11/12/2025 CS3505
///
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// @brief    This is the main entry point for the Qt Sprite Editing Software.
// ---------------------------------------------------------------------------------
#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
