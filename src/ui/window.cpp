//
// Created by hedgehog-dev on 11/24/2026.
//

#include "window.h"
#include "version.h"

#include <QString>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("File Explorer+");
    resize(750, 500);
    createMenus();
    createToolBars();
}

void MainWindow::createMenus() {
    // TODO: File, Edit, View, Help menus (Phase 1 in docs/PLAN.md)
}

void MainWindow::createToolBars() {
    // TODO: Back, Forward, Up, Refresh buttons (Phase 1 in docs/PLAN.md)
}
