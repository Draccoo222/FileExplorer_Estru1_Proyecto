#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDir>
#include <QFile>
#include <stack>
#include <QCoreApplication>
#include <QListWidgetItem>
#include "filetree.h"
#include <QInputDialog>
#include <QMessageBox>
#include "texteditor.h"


QT_BEGIN_NAMESPACE
    namespace Ui {
        class MainWindow;
    }
    QT_END_NAMESPACE

    class MainWindow : public QMainWindow
    {
        Q_OBJECT

    public:
        QIcon folderIcon;
        QIcon folderFIcon;
        QIcon binIcon;
        QIcon binFIcon;
        QIcon txtIcon;
        QString currentPath;
        FileTree* fileTree;
        MainWindow(QWidget *parent = nullptr);
        ~MainWindow();

        void updateNodePaths(Node* node, QString newParentPath);
        void loadDirectory(QString path);

        Node* createMissingParents(QString targetPath);
        void moveToBin(Node* nodeToDel);
        void restoreFromBin(Node* nodeToRestore);
        void updateRecycleBinIcon();

    private slots:
        void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
        void on_listWidget_customContextMenuRequested(const QPoint &pos);

        void on_btnCrearCarpeta_clicked();

        void on_btnCrearArchivo_clicked();

        void on_pushButton_3_clicked();

        void on_searchBtn_clicked();

        void on_fowardBtn_clicked();

        void on_backBtn_clicked();



        void on_listWidget_itemClicked(QListWidgetItem *item);

        void on_listFav_itemDoubleClicked(QListWidgetItem *item);


    private:
        Ui::MainWindow *ui;

        std::stack<QString> backStack;
        std::stack<QString> forwardStack;

        Node* clipboardNode = nullptr;
        bool isCutOperation = false;


        Node* cloneNode(Node* original);
        void pasteNode();
        void renameNode(Node* node);
    };




#endif // MAINWINDOW_H
