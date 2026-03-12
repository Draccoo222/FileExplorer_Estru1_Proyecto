#include "filetree.h"

FileTree::FileTree() {}


void FileTree::saveNodes(Node* currRoot, std::ofstream& binOut){
    if(currRoot == nullptr) return;

    binOut.write((char*)&currRoot->isDir, sizeof(bool));

    std::string pathStd = currRoot->path.toStdString();
    size_t pLength = pathStd.size();

    binOut.write((char*)&pLength, sizeof(size_t));
    binOut.write(pathStd.c_str(), pLength);

    binOut.write((char*)&currRoot->fileSize, sizeof(size_t));

    qint64 cTime = currRoot->creationDate.toMSecsSinceEpoch();
    binOut.write((char*)&cTime, sizeof(qint64));

    qint64 mTime = currRoot->lastModifiedDate.toMSecsSinceEpoch();
    binOut.write((char*)&mTime, sizeof(qint64));

    std::string ogPathStr = currRoot->originalPath.toStdString();
    size_t ogLen = ogPathStr.size();

    binOut.write((char*)&ogLen, sizeof(size_t));
    binOut.write(ogPathStr.c_str(), ogLen);


    if(!currRoot->isDir){
        std::string txtStd = currRoot->txt->text.toStdString();
        size_t length = txtStd.size();
        binOut.write((char*)&length, sizeof(size_t));
        binOut.write(txtStd.c_str(), length);
    }

    if(currRoot->isDir){
        size_t childLength = currRoot->children.size();
        binOut.write((char*)&childLength, sizeof(size_t));

        for(auto & c: currRoot->children){
            saveNodes(c, binOut);
        }
    }

}

void FileTree::searchNodes(Node* currentNode, QString searchTerm, std::vector<Node*>& results) {
    if (currentNode == nullptr) return;

    if (currentNode->getName().contains(searchTerm, Qt::CaseInsensitive)) {
        results.push_back(currentNode);
    }

    if (currentNode->isDir) {
        for (Node* child : currentNode->children) {
            searchNodes(child, searchTerm, results);
        }
    }
}

Node* FileTree::readNodes(Node* currRoot, std::ifstream& binIn){
    bool isDirTemp;
    binIn.read((char*)&isDirTemp, sizeof(bool));

    size_t pLength;
    binIn.read((char*)&pLength, sizeof(size_t));

    std::string path;
    if (pLength > 0) {
        path.resize(pLength);
        binIn.read(&path[0], pLength);
    }
    QString qPath = QString::fromStdString(path);

    Node* fileNode = new Node(qPath, isDirTemp);

    size_t fSize;
    binIn.read((char*)&fSize, sizeof(size_t));
    fileNode->fileSize = fSize;

    qint64 cTime;
    binIn.read((char*)&cTime, sizeof(qint64));
    fileNode->creationDate = QDateTime::fromMSecsSinceEpoch(cTime);

    qint64 mTime;
    binIn.read((char*)&mTime, sizeof(qint64));
    fileNode->lastModifiedDate = QDateTime::fromMSecsSinceEpoch(mTime);

    size_t ogLen;
    binIn.read((char*)&ogLen, sizeof(size_t));

    std::string ogPathStr;
    if (ogLen > 0) {
        ogPathStr.resize(ogLen);
        binIn.read(&ogPathStr[0], ogLen);
    }
    fileNode->originalPath = QString::fromStdString(ogPathStr);

    if(!isDirTemp){
        size_t txtLen;
        binIn.read((char*)&txtLen, sizeof(size_t));

        std::string txt;
        if (txtLen > 0) {
            txt.resize(txtLen);
            binIn.read(&txt[0], txtLen);
        }
        fileNode->txt->text = QString::fromStdString(txt);
    }

    if(isDirTemp){
        size_t cLength;
        binIn.read((char*)&cLength, sizeof(size_t));

        for(int i = 0; i < cLength; i++){
            fileNode->children.push_back(readNodes(fileNode, binIn));
        }
    }

    return fileNode;
}



Node* FileTree::searchFileByPath(QString path, Node* currNode){
    if(currNode == nullptr) return nullptr;

    if(currNode->path == path){
        return currNode;
    }

    if(currNode->isDir){
        for(auto & c: currNode->children){
            Node* resul = searchFileByPath(path, c);
            if (resul != nullptr) return resul;
        }
    }

    return nullptr;
}

size_t FileTree::calculateFolderSize(Node* node) {
    if (node == nullptr) return 0;

    if (!node->isDir) {
        return node->fileSize;
    }

    size_t totalSize = 0;


    for (Node* child : node->children) {
        totalSize += calculateFolderSize(child);
    }

    return totalSize;
}
