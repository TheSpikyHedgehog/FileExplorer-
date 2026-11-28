//
// Created by hedgehog-dev on 11/24/2026.
//

#ifndef FILEEXPLORERPLUS_WINDOW_H
#define FILEEXPLORERPLUS_WINDOW_H

#include <QMainWindow>

class MainWindow : public QMainWindow{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);


private:
    void createMenus();
    void createToolBars();

};



#endif //FILEEXPLORERPLUS_WINDOW_H
