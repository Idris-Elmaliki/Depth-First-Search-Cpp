#include <iostream>

class Node {
public: 
    Node* left;
    Node* right;  

    int value; 

    Node(const int& data)
    : value(data) {
        left = nullptr; 
        right = nullptr; 
    }
};

class rBST {
    Node* root; 

    bool rContains(Node* currentNode, const int& value) {
        if(currentNode == nullptr) {
            return false; 
        }

        if(currentNode->value == value) {
            return true; 
        }

        if(currentNode->value > value) {
            return rContains(currentNode->left, value); 
        }
        else {
            return rContains(currentNode->right, value);
        }
    }

    Node* rInsert(Node* currentNode, const int& value) {
        if(currentNode == nullptr) {
            return new Node(value); 
        }
        
        if(currentNode->value > value) {
            currentNode->left = rInsert(currentNode->left, value); 
        }
        else {
            currentNode->right = rInsert(currentNode->right, value); 
        }

        return currentNode; 
    }

    int minVlaue(Node* currentNode) {
        while(currentNode->left != nullptr) {
            currentNode = currentNode->left; 
        }

        return currentNode->value; 
    }

    Node* rDelete(Node* currentNode, const int& value) {
        if(currentNode == nullptr)
            return nullptr; 

        if(currentNode->value > value) {
            currentNode->left = rDelete(currentNode->left, value); 
        }
        else if(currentNode->value < value) {
            currentNode->right = rDelete(currentNode->right, value); 
        }
        else {
            if(currentNode->left == nullptr && currentNode->right == nullptr) {
                delete currentNode; 
                return nullptr; 
            }
            else if(currentNode->left == nullptr) {
                Node* temp = currentNode->right; 
                delete currentNode; 

                return temp; 
            }
            else if(currentNode->right == nullptr) {
                Node* temp = currentNode->left; 
                delete currentNode; 

                return temp; 
            }
            else {
                int subTreeMin = minVlaue(currentNode->right); 
                currentNode->value = subTreeMin; 

                currentNode->right = rDelete(currentNode->right, value); 
            }
        }
        
        return currentNode; 
    }

    // the main difference between the DFS algorithms is when & where the desired operation occurs

    void DFSPreOrder(Node* currentNode) {
        /*
        * The operation (printing in this case) we desire to perform happens first before traversing the tree
        * Hence why this is PreOrder Depth First Search!
        */
        std::cout << currentNode->value << '\n';
        
        if(currentNode->left) {
            DFSPreOrder(currentNode->left); 
        }
        if(currentNode->right) {
            DFSPreOrder(currentNode->right); 
        }
    }

    void DFSPostOrder(Node* currentNode) {
        /*
        * The operation (printing in this case) we desire to perform happens AFTER traversing the tree
        * Hence why this is PostOrder Depth First Search!
        */

        if(currentNode->left) {
            DFSPostOrder(currentNode->left);
        }
        if(currentNode->right) {
            DFSPostOrder(currentNode->right); 
        }
        
        // printing after traversing the tree!
        std::cout << currentNode->value << '\n'; 
    }

    void DFSInOrder(Node* currentNode) {
        /*
        * With DFS In Order, we do the operation in between the tree traversal
        * This allows us to actually (in this case) print the node values in a sorted order!
        */

        if(currentNode->left) {
            DFSPostOrder(currentNode->left);
        }
        // printing after traversing the left branch(es)!
        std::cout << currentNode->value << '\n';
        if(currentNode->right) {
            DFSPostOrder(currentNode->right); 
        }
    }

    void DFSDeletion(Node* currentNode) {
        if(currentNode->left) {
            DFSDeletion(currentNode->left);
        }
        if(currentNode->right) {
            DFSDeletion(currentNode->right);
        }

        delete currentNode; 
    }

public: 
    rBST()
    {
        root = nullptr;
    }

    rBST(const int& value)
    {
        root = new Node(value); 
    }

    bool rContains(const int& value) {
        return rContains(root, value); 
    }

    void rInsert(const int& value) {
        if(root == nullptr)
            root = new Node(value); 
        else 
            rInsert(root, value); 
    }

    void rDelete(const int& value) {
        root = rDelete(root, value);  
    }

    void DFSPreOrder() {
        return DFSPreOrder(root); 
    }

    void DFSPostOrder() {
        return DFSPostOrder(root); 
    }

    void DFSInOrder() {
        return DFSInOrder(root); 
    }

    /* 
    * Best to use PostOrder for the destructor!
    * PostOrder ensures that only leaf nodes get deleted!
    */
    ~rBST() {
        DFSDeletion(root); 
    }
};