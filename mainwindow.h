#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDir>
#include <QFile>
#include <QListWidgetItem>
#include "SimpleDirectoryList.h"


QT_BEGIN_NAMESPACE
    namespace Ui {
        class MainWindow;
    }
    QT_END_NAMESPACE

    class MainWindow : public QMainWindow
    {
        Q_OBJECT

    public:
        QString currentPath;
        SimpleDirectoryList currentFiles;
        MainWindow(QWidget *parent = nullptr);
        ~MainWindow();
        void loadDirectory(QString path);

    private slots:
        void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

    private:
        Ui::MainWindow *ui;
    };



#endif // MAINWINDOW_H
