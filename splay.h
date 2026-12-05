#ifndef SPLAY_H
#define SPLAY_H

#include <iostream>
#include <sstream>
#include <string>

template <class T>
class SplayTree
{
private:
    struct Node
    {
        T data;
        Node *left;
        Node *right;
        Node *parent;

        Node(T value)
        {
            data = value;
            left = nullptr;
            right = nullptr;
            parent = nullptr;
        }
    };

    Node *root;

    // Rotacion a la derecha
    void rotateRight(Node *x)
    {
        Node *y = x->left;

        if (y == nullptr)
            return;

        x->left = y->right;

        if (y->right != nullptr)
            y->right->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->right = x;
        x->parent = y;
    }

    // Rotacion a la izquierda
    void rotateLeft(Node *x)
    {
        Node *y = x->right;

        if (y == nullptr)
            return;

        x->right = y->left;

        if (y->left != nullptr)
            y->left->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    // Operacion Splay Bottom-Up
    void splay(Node *x)
    {
        if (x == nullptr)
            return;

        while (x->parent != nullptr)
        {

            Node *p = x->parent;
            Node *g = p->parent;

            // Zig
            if (g == nullptr)
            {
                if (x == p->left)
                    rotateRight(p);
                else
                    rotateLeft(p);
            }

            // Zig-Zig izquierda
            else if (x == p->left && p == g->left)
            {
                rotateRight(g);
                rotateRight(p);
            }

            // Zig-Zig derecha
            else if (x == p->right && p == g->right)
            {
                rotateLeft(g);
                rotateLeft(p);
            }

            // Zig-Zag izquierda-derecha
            else if (x == p->right && p == g->left)
            {
                rotateLeft(p);
                rotateRight(g);
            }

            // Zig-Zag derecha-izquierda
            else
            {
                rotateRight(p);
                rotateLeft(g);
            }
        }
    }

    Node *searchNode(const T &value) const
    {
        Node *current = root;

        while (current != nullptr)
        {
            if (value == current->data)
                return current;
            else if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        return nullptr;
    }

    void destroy(Node *node)
    {
        if (node == nullptr)
            return;

        destroy(node->left);
        destroy(node->right);

        delete node;
    }

    void inorder(Node *node, std::stringstream &aux) const
    {
        if (node == nullptr)
            return;

        inorder(node->left, aux);

        if (aux.tellp() > 1)
            aux << " ";

        aux << node->data;

        inorder(node->right, aux);
    }

    void preorder(Node *node, std::stringstream &aux) const
    {
        if (node == nullptr)
            return;

        if (aux.tellp() > 1)
            aux << " ";

        aux << node->data;

        preorder(node->left, aux);
        preorder(node->right, aux);
    }

public:
    // Constructor
    SplayTree()
    {
        root = nullptr;
    }

    // Destructor
    ~SplayTree()
    {
        destroy(root);
    }

    // Insertar elemento
    void add(const T &value)
    {
        if (root == nullptr)
        {
            root = new Node(value);
            return;
        }

        Node *current = root;
        Node *parent = nullptr;

        while (current != nullptr)
        {
            parent = current;

            if (value < current->data)
                current = current->left;
            else if (value > current->data)
                current = current->right;
            else
            {
                splay(current);
                return;
            }
        }

        Node *newNode = new Node(value);
        newNode->parent = parent;

        if (value < parent->data)
            parent->left = newNode;
        else
            parent->right = newNode;

        splay(newNode);
    }

    // Buscar elemento
    bool find(const T &value)
    {
        Node *current = root;
        Node *last = nullptr;

        while (current != nullptr)
        {
            last = current;

            if (value == current->data)
            {
                splay(current);
                return true;
            }

            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        if (last != nullptr)
            splay(last);

        return false;
    }

    // Eliminar elemento
    void remove(const T &value)
    {
        if (!find(value))
            return;

        Node *oldRoot = root;
        Node *leftSubtree = oldRoot->left;
        Node *rightSubtree = oldRoot->right;

        if (leftSubtree != nullptr)
            leftSubtree->parent = nullptr;

        if (rightSubtree != nullptr)
            rightSubtree->parent = nullptr;

        delete oldRoot;

        if (leftSubtree == nullptr)
        {
            root = rightSubtree;
        }
        else
        {
            root = leftSubtree;

            // Llevar el maximo del subarbol izquierdo a la raiz
            Node *maximum = leftSubtree;

            while (maximum->right != nullptr)
                maximum = maximum->right;

            splay(maximum);

            root->right = rightSubtree;

            if (rightSubtree != nullptr)
                rightSubtree->parent = root;
        }
    }

    // Recorrido Inorder
    std::string inorder() const
    {
        std::stringstream aux;

        aux << "[";

        inorder(root, aux);

        aux << "]";

        return aux.str();
    }

    // Recorrido Preorder
    std::string preorder() const
    {
        std::stringstream aux;

        aux << "[";

        preorder(root, aux);

        aux << "]";

        return aux.str();
    }
};

#endif
