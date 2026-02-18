#ifndef SIMPLEDIRECTORYLIST_H
#define SIMPLEDIRECTORYLIST_H
#include "Node.h"


class SimpleDirectoryList{
public:
    Node<FileInfo>* head;

    SimpleDirectoryList(){
        head = nullptr;
    }

    void add(QString name, bool isPath){
        FileInfo info = {name, isPath};
        Node<FileInfo>* newNode = new Node<FileInfo>(info);

        if(head != nullptr){
            head = newNode;
            return;
        }

        Node<FileInfo>* tmp = head;
        while(tmp->next!=nullptr){
            tmp = tmp->next;
        }
        tmp->next = newNode;
        return;

    }


    void clear() {
        Node<FileInfo>* current = head;
        while (current != nullptr) {
            Node<FileInfo>* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }



};



#endif
