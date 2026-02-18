#include "mainwindow.h"
#include "./ui_mainwindow.h"



MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow){

    ui->setupUi(this);
    loadDirectory("C:/");
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::loadDirectory(QString path) {
    currentPath = path;
    ui->lineEditPath->setText(currentPath);

    ui->listWidget->clear();
    currentFiles.clear();

    QDir dir(currentPath);
    QFileInfoList list = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);

    for (int i = 0; i < list.size(); ++i) {
        QFileInfo fileInfo = list.at(i);

        currentFiles.add(fileInfo.fileName(), fileInfo.isDir());

        ui->listWidget->addItem(fileInfo.fileName());
    }
}
void MainWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString nombreSeleccionado = item->text();

    if (nombreSeleccionado.startsWith("[DIR] ")) {

        QString realName = nombreSeleccionado.replace("[DIR] ", "");


        QString newPath = currentPath + "/" + realName;

        newPath = QDir::cleanPath(newPath);

        loadDirectory(newPath);
    }
}

