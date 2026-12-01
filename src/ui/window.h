//
// Created by hedgehog-dev on 11/24/2026.
//

#ifndef FILEEXPLORERPLUS_WINDOW_H
#define FILEEXPLORERPLUS_WINDOW_H

#include <QApplication>
#include <QMainWindow>
#include <QLineEdit>

class QVBoxLayout;

class MainWindow : public QMainWindow{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);


private:
    QMenuBar* m_menuBar = nullptr;
    QWidget* m_topArea = nullptr;
    QVBoxLayout* m_topLayout = nullptr;
    QLineEdit* m_pathBar = nullptr;
    void createMenus();
    void createToolBars();



};



#endif //FILEEXPLORERPLUS_WINDOW_H
