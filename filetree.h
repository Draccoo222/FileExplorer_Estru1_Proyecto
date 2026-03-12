#ifndef FILETREE_H
#define FILETREE_H
#include "Node.h"
#include <fstream>



class FileTree
{
    public:
        Node* root;
        Node* curNode;
        FileTree();

        void saveNodes(Node* currRoot, std::ofstream& binOut);
        Node* readNodes(Node* currRoot, std::ifstream& binIn);

        Node* searchFileByPath(QString path, Node* currNode);


        void searchNodes(Node* currentNode, QString searchTerm, std::vector<Node*>& results);

        size_t calculateFolderSize(Node* node);
    private:



};

#endif
