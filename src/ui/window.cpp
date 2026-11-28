//
// Created by hedgehog-dev on 11/24/2026.
//

#include "window.h"
#include "version.h"
#include <QString>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QMessageBox>



MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("File Explorer+");
    resize(750, 550);

    createMenus();
    createToolBars();
}

void MainWindow::createMenus() {
    QMenu* fileMenu = menuBar()->addMenu("File");


}

void MainWindow::createToolBars() {
    // TODO: Back, Forward, Up, Refresh buttons (Phase 1 in docs/PLAN.md)
}
