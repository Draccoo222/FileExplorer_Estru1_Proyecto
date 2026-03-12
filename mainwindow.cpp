#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDebug>
#include <QMenu>

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow){
    this->fileTree = new FileTree();

    ui->setupUi(this);
    connect(ui->listWidget, &QListWidget::itemClicked, this, &MainWindow::on_listWidget_itemClicked);
    QString appPath = QCoreApplication::applicationDirPath();
    QString diskPath = appPath + "/disk.bin";

    fileTree->root = new Node("C:/", true);

    if(QFile::exists(diskPath)){
        std::ifstream dirBin;
        dirBin.open(diskPath.toStdString(), std::ios::binary);
        delete fileTree->root;
        fileTree->root = fileTree->readNodes(fileTree->root, dirBin);
        dirBin.close();
    }

    folderIcon.addFile(":/res/icons/folder.png");
    folderFIcon.addFile(":/res/icons/folderFull.png");
    binIcon.addFile(":/res/icons/binEmpty.png");
    binFIcon.addFile(":/res/icons/binFull.png");
    txtIcon.addFile(":/res/icons/txt.png");

    ui->listWidget->setContextMenuPolicy(Qt::CustomContextMenu);

    Node* recycleNode = fileTree->searchFileByPath("C://$Recycle.Bin", fileTree->root);

    if (recycleNode == nullptr) {
        recycleNode = fileTree->searchFileByPath("C:/$Recycle.Bin", fileTree->root);
    }
    if (recycleNode == nullptr) {
        recycleNode = new Node("$Recycle.Bin", true);
        recycleNode->path = "C://$Recycle.Bin";

        fileTree->root->insertChild(recycleNode);
    }

    QListWidgetItem *binItem = new QListWidgetItem("Recycle Bin");

    if (recycleNode->children.empty()) {
        binItem->setIcon(binIcon);
    } else {
        binItem->setIcon(binFIcon);
    }
    binItem->setData(Qt::UserRole, recycleNode->path);

    ui->listFav->addItem(binItem);


    loadDirectory("C:/");
}

MainWindow::~MainWindow()
{
    QString appPath = QCoreApplication::applicationDirPath();
    QString diskPath = appPath + "/disk.bin";
    std::ofstream oBin;

    oBin.open(diskPath.toStdString(), std::ios::binary);

    fileTree->saveNodes(fileTree->root, oBin);
    oBin.close();
    delete ui;
}


void MainWindow::loadDirectory(QString path) {
    currentPath = path;
    ui->lineEditPath->setText(currentPath);

    ui->listWidget->clear();

    Node* currRoot = fileTree->searchFileByPath(path, fileTree->root);

    if(currRoot != nullptr && currRoot->isDir){
        for(auto & c: currRoot->children){

            QString cName = c->getName();
            QListWidgetItem* itm = new QListWidgetItem(cName);

            if (c->path == "C://$Recycle.Bin" || c->path == "C:/$Recycle.Bin") {
                continue;
            }

            if(c->isDir){
                if(c->children.empty()){
                    itm->setIcon(folderIcon);
                }else{
                    itm->setIcon(folderFIcon);
                }
            }else{
                 itm->setIcon(txtIcon);
            }

            itm->setData(Qt::UserRole, QVariant::fromValue(static_cast<void*>(c)));
            ui->listWidget->addItem(itm);
        }
    }
}
void MainWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QVariant secretData = item->data(Qt::UserRole);
    if (secretData.isValid()) {
        Node* clickedNode = static_cast<Node*>(secretData.value<void*>());

        if (clickedNode->isDir) {
            backStack.push(currentPath);

            while (!forwardStack.empty()) {
                forwardStack.pop();
            }

            loadDirectory(clickedNode->path);

        } else {
            TextEditor* editor = new TextEditor(this);
            editor->setFile(clickedNode);
            editor->exec();
        }
    } else {
        QString curName = item->text();
        Node* curFile = fileTree->searchFileByPath(currentPath+ "/" +curName, fileTree->root);

        if(curFile != nullptr){
            if (curFile->isDir) {
                backStack.push(currentPath);

                while (!forwardStack.empty()) {
                    forwardStack.pop();
                }
                loadDirectory(curFile->path);
            }
            else {
                TextEditor editor(this);

                editor.setFile(curFile);
                editor.exec();
            }
        }
    }
}


void MainWindow::on_btnCrearCarpeta_clicked()
{
    bool ok;
    bool success = false;

    QString name = QInputDialog::getText(this, "Create Directory",
        "Directory Name:", QLineEdit::Normal, "New Directory", &ok);

    Node* currDir = fileTree->searchFileByPath(currentPath, fileTree->root);

    if(ok && !name.isEmpty()){
        if(currDir!= nullptr){
            success = currDir->insertChild(new Node(name, true));
        }

        if(success){
            QMessageBox::about(this, "Operation Succes", "File Created Succesfully!");
        }else{
             QMessageBox::warning(this, "Error", "Couldn't create file!");
        }
    }else if (ok && name.isEmpty()){
        QMessageBox::warning(this, "Error", "Can't create a file with an empty name!");
    }

    loadDirectory(currentPath);
}


void MainWindow::on_btnCrearArchivo_clicked()
{
    bool ok;
    bool success = false;

    QString name = QInputDialog::getText(this, "Create text file",
                                         "Text file Name:", QLineEdit::Normal, "new", &ok);

    Node* currDir = fileTree->searchFileByPath(currentPath, fileTree->root);

    if(ok && !name.isEmpty()){
        if(currDir!= nullptr){
            success = currDir->insertChild(new Node(name, false));
        }

        if(success){
            QMessageBox::about(this, "Operation Succes", "Text file Created Succesfully!");
        }else{
            QMessageBox::warning(this, "Error", "Couldn't create text file!");
        }
    }else if (ok && name.isEmpty()){
        QMessageBox::warning(this, "Error", "Can't create a text file with an empty name!");
    }


    loadDirectory(currentPath);
}

void MainWindow::on_pushButton_3_clicked()
{

        if (currentPath == "C:/" || currentPath == "C://") {
            QMessageBox::warning(this, "Error", "You are already on the root dir!");
            return;
        }

        QString fatherPath;


        if (currentPath.startsWith("C://")) {

            fatherPath = currentPath.section('/', 0, 2);
        } else {

            fatherPath = currentPath.section('/', 0, 1);
        }


        if (fatherPath == "C:" || fatherPath == "C://") {
            fatherPath = "C:/";
        }


        if (fatherPath == currentPath) {
            fatherPath = "C:/";
        }


        backStack.push(currentPath);
        while (!forwardStack.empty()) {
            forwardStack.pop();
        }


        loadDirectory(fatherPath);


}


void MainWindow::on_searchBtn_clicked()
{
    QString searchTerm = ui->lineEditPath->text();

    if (searchTerm.isEmpty()) return;

    std::vector<Node*> searchResults;


    fileTree->searchNodes(fileTree->root, searchTerm, searchResults);

    ui->listWidget->clear();


    for (Node* result : searchResults) {
        QListWidgetItem *item = new QListWidgetItem(result->getName());

        if (result->isDir) {
            item->setIcon(folderIcon);
        } else {
            item->setIcon(txtIcon);
        }

        item->setData(Qt::UserRole, QVariant::fromValue(static_cast<void*>(result)));

        ui->listWidget->addItem(item);
    }
}

void MainWindow::on_listWidget_customContextMenuRequested(const QPoint &pos)
{
    QMenu contextMenu(this);

    QListWidgetItem *clickedItem = ui->listWidget->itemAt(pos);
    Node* clickedNode = nullptr;


    if (clickedItem != nullptr) {
        QVariant secretData = clickedItem->data(Qt::UserRole);
        clickedNode = static_cast<Node*>(secretData.value<void*>());


        QAction *actionOpen = new QAction("Open", this);
        connect(actionOpen, &QAction::triggered, this, [this, clickedItem]() {
            on_listWidget_itemDoubleClicked(clickedItem);
        });
        contextMenu.addAction(actionOpen);


        if (currentPath.contains("$Recycle.Bin")) {

            QAction *actionRestore = new QAction("Restore", this);
            connect(actionRestore, &QAction::triggered, this, [this, clickedNode]() {
                restoreFromBin(clickedNode);
            });
            contextMenu.addAction(actionRestore);

        } else {

            QAction *actionCut = new QAction("Cut", this);
            connect(actionCut, &QAction::triggered, this, [this, clickedNode]() {
                clipboardNode = clickedNode;
                isCutOperation = true;
            });
            contextMenu.addAction(actionCut);


            QAction *actionCopy = new QAction("Copy", this);
            connect(actionCopy, &QAction::triggered, this, [this, clickedNode]() {
                clipboardNode = clickedNode;
                isCutOperation = false;
            });
            contextMenu.addAction(actionCopy);


            QAction *actionRename = new QAction("Rename", this);
            connect(actionRename, &QAction::triggered, this, [this, clickedNode]() {
                renameNode(clickedNode);
            });
            contextMenu.addAction(actionRename);

            // Eliminar
            QAction *actionDelete = new QAction("Delete", this);
            connect(actionDelete, &QAction::triggered, this, [this, clickedNode]() {
                moveToBin(clickedNode);
            });
            contextMenu.addAction(actionDelete);

            // Favoritos (Solo para directorios)
            if (clickedNode != nullptr && clickedNode->isDir) {
                QAction *actionFav = new QAction("Add to Favorites", this);
                connect(actionFav, &QAction::triggered, this, [this, clickedNode]() {
                    QListWidgetItem *favItem = new QListWidgetItem(clickedNode->getName());
                    favItem->setIcon(folderIcon);
                    favItem->setData(Qt::UserRole, clickedNode->path);
                    ui->listFav->addItem(favItem);
                });
                contextMenu.addAction(actionFav);
            }
        }
        contextMenu.addSeparator();
    }

    QAction *actionReturn = new QAction("Return to Father", this);
    connect(actionReturn, &QAction::triggered, this, &MainWindow::on_pushButton_3_clicked);
    contextMenu.addAction(actionReturn);

    if (!currentPath.contains("$Recycle.Bin")) {

        if (clipboardNode != nullptr) {
            QAction *actionPaste = new QAction("Paste", this);
            connect(actionPaste, &QAction::triggered, this, [this]() {
                pasteNode();
            });
            contextMenu.addAction(actionPaste);
            contextMenu.addSeparator();
        }


        QAction *actionCreateDir = new QAction("Create Directory", this);
        connect(actionCreateDir, &QAction::triggered, this, &MainWindow::on_btnCrearCarpeta_clicked);
        contextMenu.addAction(actionCreateDir);


        QAction *actionCreateFile = new QAction("Create File", this);
        connect(actionCreateFile, &QAction::triggered, this, &MainWindow::on_btnCrearArchivo_clicked);
        contextMenu.addAction(actionCreateFile);
    }


    contextMenu.exec(ui->listWidget->mapToGlobal(pos));
}


void MainWindow::on_fowardBtn_clicked()
{
    if (forwardStack.empty()) return;

    backStack.push(currentPath);

    QString nextPath = forwardStack.top();
    forwardStack.pop();

    loadDirectory(nextPath);
}


void MainWindow::on_backBtn_clicked()
{
    if (backStack.empty()) return;

    forwardStack.push(currentPath);

    QString previousPath = backStack.top();
    backStack.pop();

    loadDirectory(previousPath);
}

void MainWindow::on_listWidget_itemClicked(QListWidgetItem *item)
{
    qDebug() << "¡Clic detectado en el archivo!";
    QVariant secretData = item->data(Qt::UserRole);

    if (secretData.isValid()) {
        Node* clickedNode = static_cast<Node*>(secretData.value<void*>());


        ui->listMeta->clear();
        ui->listMeta->addItem("Name: " + clickedNode->getName());

        QString typeStr = clickedNode->isDir ? "File Folder" : "Text Document";
        ui->listMeta->addItem("Type: " + typeStr);
        ui->listMeta->addItem("Path: " + clickedNode->path);

        size_t displaySize = 0;
        if (clickedNode->isDir) {
            displaySize = fileTree->calculateFolderSize(clickedNode);
        } else {
            displaySize = clickedNode->fileSize;
        }

        ui->listMeta->addItem("Size: " + QString::number(displaySize) + " bytes");


        QString cDateStr = clickedNode->creationDate.toString("dd/MM/yyyy hh:mm:ss AP");
        ui->listMeta->addItem("Created: " + cDateStr);

        QString mDateStr = clickedNode->lastModifiedDate.toString("dd/MM/yyyy hh:mm:ss AP");
        ui->listMeta->addItem("Modified: " + mDateStr);



    }
}

Node* MainWindow::createMissingParents(QString targetPath) {

    QString cleanPath = targetPath;
    cleanPath.replace("C://", "");
    QStringList parts = cleanPath.split("/", Qt::SkipEmptyParts);

    Node* current = fileTree->root;
    QString buildPath = "C://";


    for (const QString& part : parts) {
        if (buildPath != "C://") buildPath += "/";
        buildPath += part;

        Node* nextNode = fileTree->searchFileByPath(buildPath, fileTree->root);

        if (nextNode == nullptr) {
            nextNode = new Node(buildPath, true);
            current->children.push_back(nextNode);
        }
        current = nextNode;
    }
    return current;
}

void MainWindow::restoreFromBin(Node* nodeToRestore) {
    Node* binNode = fileTree->searchFileByPath("C://$Recycle.Bin", fileTree->root);
    for (int i = 0; i < binNode->children.size(); i++) {
        if (binNode->children[i] == nodeToRestore) {
            binNode->children.erase(binNode->children.begin() + i);
            break;
        }
    }

    QString originalParentPath = nodeToRestore->originalPath.left(nodeToRestore->originalPath.lastIndexOf("/"));
    if (originalParentPath == "C:" || originalParentPath == "C://" || originalParentPath == "C:/") {
        originalParentPath = "C:/";
    }

    Node* parentNode = fileTree->searchFileByPath(originalParentPath, fileTree->root);
    if (parentNode == nullptr) {
        parentNode = createMissingParents(originalParentPath);
    }

    QString baseName = nodeToRestore->getName();
    QString newName = baseName;
    int counter = 2;

    auto nameExists = [&](const QString& nameToCheck) {
        for (Node* child : parentNode->children) {
            if (child->getName() == nameToCheck) return true;
        }
        return false;
    };

    while (nameExists(newName)) {
        newName = baseName + "(" + QString::number(counter) + ")";
        counter++;
    }

    if (newName != baseName) {
        int lastSlash = nodeToRestore->path.lastIndexOf("/");
        nodeToRestore->path = nodeToRestore->path.left(lastSlash) + "/" + newName;
    }

    parentNode->children.push_back(nodeToRestore);

    updateNodePaths(nodeToRestore, originalParentPath);

    updateRecycleBinIcon();
    loadDirectory(currentPath);
}

void MainWindow::moveToBin(Node* nodeToDel) {
    if (nodeToDel->path.contains("$Recycle.Bin")) return;

    nodeToDel->originalPath = nodeToDel->path;

    QString parentPath = nodeToDel->path.left(nodeToDel->path.lastIndexOf("/"));

    if (parentPath == "C:" || parentPath == "C://" || parentPath == "C:/") {
        parentPath = "C:/";
    }

    Node* parentNode = fileTree->searchFileByPath(parentPath, fileTree->root);
    if (parentNode) {

        for (int i = 0; i < parentNode->children.size(); i++) {
            if (parentNode->children[i] == nodeToDel) {
                parentNode->children.erase(parentNode->children.begin() + i);
                break;
            }
        }
    }
    Node* binNode = fileTree->searchFileByPath("C://$Recycle.Bin", fileTree->root);
    binNode->children.push_back(nodeToDel);

    updateNodePaths(nodeToDel, binNode->path);
    updateRecycleBinIcon();
    loadDirectory(currentPath);
}

void MainWindow::updateNodePaths(Node* node, QString newParentPath) {
    if (node == nullptr) return;


    QString newPath;
    if (newParentPath == "C:/" || newParentPath == "C://") {
        newPath = "C://" + node->getName();
    } else {
        newPath = newParentPath + "/" + node->getName();
    }

    node->path = newPath;

    for (Node* child : node->children) {
        updateNodePaths(child, node->path);
    }
}

void MainWindow::updateRecycleBinIcon() {
    Node* binNode = fileTree->searchFileByPath("C://$Recycle.Bin", fileTree->root);

    if (binNode != nullptr) {
        for (int i = 0; i < ui->listFav->count(); i++) {
            QListWidgetItem* item = ui->listFav->item(i);

            if (item->text() == "Recycle Bin") {

                if (binNode->children.empty()) {
                    item->setIcon(binIcon);
                } else {
                    item->setIcon(binFIcon);
                }
                break;
            }
        }
    }
}

void MainWindow::on_listFav_itemDoubleClicked(QListWidgetItem *item)
{
    QString targetPath = item->data(Qt::UserRole).toString();

    Node* targetNode = fileTree->searchFileByPath(targetPath, fileTree->root);

    if (targetNode != nullptr && targetNode->isDir) {
        backStack.push(currentPath);
        while (!forwardStack.empty()) {
            forwardStack.pop();
        }
        loadDirectory(targetPath);
    } else {
        QMessageBox::warning(this, "Error", "This directory no longer exists!");
    }
}

Node* MainWindow::cloneNode(Node* original) {
    if (original == nullptr) return nullptr;

    Node* copy = new Node(original->path, original->isDir);
    copy->fileSize = original->fileSize;

    copy->creationDate = QDateTime::currentDateTime();
    copy->lastModifiedDate = QDateTime::currentDateTime();

    if (!original->isDir && original->txt != nullptr) {
        copy->txt->text = original->txt->text;
    }

    for (Node* child : original->children) {
        copy->children.push_back(cloneNode(child));
    }

    return copy;
}

void MainWindow::pasteNode() {
    if (clipboardNode == nullptr) return;

    Node* currentDirNode = fileTree->searchFileByPath(currentPath, fileTree->root);
    if (currentDirNode == nullptr || !currentDirNode->isDir) return;

    if (currentPath.startsWith(clipboardNode->path) && currentPath != "C:/" && currentPath != "C://") {
        QMessageBox::warning(this, "Error", "Cannot paste a folder into itself!");
        return;
    }

    Node* nodeToInsert = nullptr;

    if (isCutOperation) {
        QString oldParentPath = clipboardNode->path.left(clipboardNode->path.lastIndexOf("/"));
        if (oldParentPath == "C:" || oldParentPath == "C://" || oldParentPath == "C:/") oldParentPath = "C:/";

        if (oldParentPath == currentPath || oldParentPath == "C://" && currentPath == "C:/") {
            clipboardNode = nullptr;
            isCutOperation = false;
            return;
        }

        Node* oldParent = fileTree->searchFileByPath(oldParentPath, fileTree->root);
        if (oldParent) {
            for (int i = 0; i < oldParent->children.size(); i++) {
                if (oldParent->children[i] == clipboardNode) {
                    oldParent->children.erase(oldParent->children.begin() + i);
                    break;
                }
            }
        }
        nodeToInsert = clipboardNode;
    } else {
        nodeToInsert = cloneNode(clipboardNode);
    }

    QString baseName = nodeToInsert->getName();
    QString newName = baseName;
    int counter = 2;

    auto nameExists = [&](const QString& nameToCheck) {
        for (Node* child : currentDirNode->children) {
            if (child->getName() == nameToCheck) return true;
        }
        return false;
    };

    while (nameExists(newName)) {
        newName = baseName + "(" + QString::number(counter) + ")";
        counter++;
    }

    if (newName != baseName) {
        int lastSlash = nodeToInsert->path.lastIndexOf("/");
        nodeToInsert->path = nodeToInsert->path.left(lastSlash) + "/" + newName;
    }

    currentDirNode->children.push_back(nodeToInsert);
    updateNodePaths(nodeToInsert, currentPath);

    if (isCutOperation) {
        clipboardNode = nullptr;
        isCutOperation = false;
    }

    loadDirectory(currentPath);
}


void MainWindow::renameNode(Node* node) {
    bool ok;
    QString newName = QInputDialog::getText(this, "Rename", "New name:", QLineEdit::Normal, node->getName(), &ok);

    if (ok && !newName.isEmpty() && newName != node->getName()) {
        Node* parentNode = fileTree->searchFileByPath(currentPath, fileTree->root);
        if (parentNode) {
            for (Node* child : parentNode->children) {
                if (child->getName() == newName) {
                    QMessageBox::warning(this, "Error", "A file or folder with that name already exists!");
                    return;
                }
            }
        }

        int lastSlash = node->path.lastIndexOf("/");
        node->path = node->path.left(lastSlash) + "/" + newName;

        updateNodePaths(node, currentPath);
        loadDirectory(currentPath);
    }
}
