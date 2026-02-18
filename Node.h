#ifndef NODE_H
#define NODE_H
#include <qstring.h>


template <typename T>
struct Node{
    T data;
    Node<T>* next;

    Node(T val){
        data = val ;
        next =nullptr;
    }
};

struct FileInfo {
    QString name;
    bool isDirectory;
};



#endif // NODE_H
