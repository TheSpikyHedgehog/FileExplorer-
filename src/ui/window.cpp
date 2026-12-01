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
#include <QVBoxLayout>



MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("File Explorer+");
    resize(750, 550);

    setStyleSheet(R"(
    QWidget {
        font-family: "Segoe UI Variable Text", "Segoe UI";
        font-size: 9pt;
        color: #1a1a1a;
    }
    QMainWindow {
        background: #ffffff;              /* white content area */
    }
    QWidget#topArea {
        background: #f3f3f3;              /* light grey strip at the top */
    }

    QMenuBar {
        background: transparent;
        border-top: 1px solid #e0e0e0;    /* faint line between the path bar and menu bar */
        padding-top: 4px;                 /* space between that line and the menu titles */
    }
    QMenuBar::item {
        background: transparent;
        padding: 4px 10px;
        border-radius: 4px;
    }
    QMenuBar::item:selected {             /* mouse over a menu title */
        background: #e5e5e5;
    }
    QMenuBar::item:pressed {              /* menu is open */
        background: #dadada;
    }

    QMenu {                               /* the drop-down list */
        background: #f9f9f9;
        border: 1px solid #d6d6d6;
        padding: 4px;
    }
    QMenu::item {
        padding: 6px 28px 6px 12px;
        border-radius: 4px;
    }
    QMenu::item:selected {
        background: #ebebeb;
    }
    QMenu::separator {
        height: 1px;
        background: #e0e0e0;
        margin: 4px 8px;
    }

    QLineEdit {                           /* the path bar */
        background: #ffffff;
        border: 1px solid #e5e5e5;
        border-radius: 4px;
        padding: 4px 8px;
        selection-background-color: #cce4f7;
        selection-color: #1a1a1a;
    }
    QLineEdit:hover {
        border-color: #cfcfcf;
    }
    )");

    createMenus();
    createToolBars();
}

void MainWindow::createMenus() {
    m_topArea = new QWidget(this);
    m_topArea->setObjectName("topArea");   // lets the stylesheet target only this widget
    m_topLayout = new QVBoxLayout(m_topArea);
    m_menuBar = new QMenuBar(this);
    QMenu const* fileMenu = m_menuBar->addMenu("File");
    // fileMenu->addAction("New", this, &MainWindow::open);
    QMenu const* viewMenu = m_menuBar->addMenu("View");
    QMenu const* optionMenu = m_menuBar->addMenu("Options");
    m_pathBar = new QLineEdit(this);
    m_topLayout->addWidget(m_pathBar);
    m_topLayout->addWidget(m_menuBar);
    m_topLayout->setContentsMargins(8, 6, 8, 4);   // left, top, right, bottom
    m_topLayout->setSpacing(4);                     // gap between the path bar and menu bar
    setMenuWidget(m_topArea);
}

void MainWindow::createToolBars() {
    // TODO: Back, Forward, Up, Refresh buttons (Phase 1 in docs/PLAN.md)
}
