#ifndef NODE_H
#define NODE_H
#include <qstring.h>
#include <QColor>
#include <vector>
#include <QDateTime>

struct TextFile{
    QString text;

    TextFile(){
        text = "";
    }

};


struct Node{
    QString originalPath;
    QString path;
    std::vector<Node*> children;
    QDateTime creationDate;
    QDateTime lastModifiedDate;
    size_t fileSize;

    bool isDir;

    TextFile* txt;


    Node(QString path, bool isDir): path(path), isDir(isDir){
        if(!isDir){
            txt = new TextFile();
        }else{
            txt = nullptr;
        }
        creationDate = QDateTime::currentDateTime();
        lastModifiedDate = creationDate;
        fileSize = 0;
    }

    bool insertChild(Node* son){
        if(son == nullptr || son->getName() == "" || son->getName() == "."){
            return false;
        }


        bool reserved;
        int cont = 1;
        QString nameIdea = son->getName();
        QString originalName = son->getName();
        QString baseName = originalName;
        QString extension = "";

        int dotIndex = originalName.lastIndexOf(".");

        if(dotIndex != -1 && !son->isDir) {
            baseName = originalName.left(dotIndex);
            extension = originalName.mid(dotIndex);
        }

        do{
            reserved = false;

            for(auto & c: children){
                if(c->getName() == nameIdea){
                    reserved = true;
                    break;
                }
            }

            if(reserved){
                cont++;
                nameIdea = baseName + "(" + QString::number(cont) + ")" + extension;
            }

        }while(reserved);


         son->path = this->path + "/" + nameIdea;


        children.push_back(son);

        return true;
    }

    QString getName(){
        return path.mid(path.lastIndexOf("/") + 1);
    }
    std::vector<Node*> getChildren();

    bool hasChild(){
        return (children.size() > 0);
    }


    ~Node(){
        if (txt != nullptr) {
            delete txt;
        }
        if(hasChild()){
        for(auto& c: children){
            delete c;
        }
        }
    }

};


#endif // NODE_H
