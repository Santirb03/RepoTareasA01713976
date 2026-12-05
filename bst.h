#ifndef BST_H_
#define BST_H_

#include <string>
#include <sstream>
#include <queue>
#include <algorithm>

template <class T>
class BST
{
private:
    struct TreeNode
    {
        T value;
        TreeNode *left;
        TreeNode *right;

        TreeNode(T val) : value(val), left(nullptr), right(nullptr) {}
    };

    TreeNode *root;

    void add(TreeNode *&node, T val)
    {
        if (node == nullptr)
        {
            node = new TreeNode(val);
        }
        else if (val < node->value)
        {
            add(node->left, val);
        }
        else if (val > node->value)
        {
            add(node->right, val);
        }
    }

    void preorder(TreeNode *node, std::stringstream &ss, bool &first) const
    {
        if (node == nullptr)
            return;

        if (!first)
            ss << " ";
        ss << node->value;
        first = false;

        preorder(node->left, ss, first);
        preorder(node->right, ss, first);
    }

    void inorder(TreeNode *node, std::stringstream &ss, bool &first) const
    {
        if (node == nullptr)
            return;

        inorder(node->left, ss, first);

        if (!first)
            ss << " ";
        ss << node->value;
        first = false;

        inorder(node->right, ss, first);
    }

    void postorder(TreeNode *node, std::stringstream &ss, bool &first) const
    {
        if (node == nullptr)
            return;

        postorder(node->left, ss, first);
        postorder(node->right, ss, first);

        if (!first)
            ss << " ";
        ss << node->value;
        first = false;
    }

    void levelorder(TreeNode *node, std::stringstream &ss) const
    {
        if (node == nullptr)
            return;

        std::queue<TreeNode *> q;
        q.push(node);

        bool first = true;

        while (!q.empty())
        {
            TreeNode *current = q.front();
            q.pop();

            if (!first)
                ss << " ";
            ss << current->value;
            first = false;

            if (current->left != nullptr)
            {
                q.push(current->left);
            }

            if (current->right != nullptr)
            {
                q.push(current->right);
            }
        }
    }

    int height(TreeNode *node) const
    {
        if (node == nullptr)
            return 0;

        return 1 + std::max(height(node->left), height(node->right));
    }

    void clear(TreeNode *node)
    {
        if (node == nullptr)
            return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}

    ~BST()
    {
        clear(root);
    }

    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;

    void add(T val)
    {
        add(root, val);
    }

    std::string visit() const
    {
        std::stringstream ss;
        bool first;

        ss << "[";
        first = true;
        preorder(root, ss, first);
        ss << "]\n";

        ss << "[";
        first = true;
        inorder(root, ss, first);
        ss << "]\n";

        ss << "[";
        first = true;
        postorder(root, ss, first);
        ss << "]\n";

        ss << "[";
        levelorder(root, ss);
        ss << "]";

        return ss.str();
    }

    int height() const
    {
        return height(root);
    }

    std::string ancestors(T val) const
    {
        std::stringstream ss;
        TreeNode *current = root;
        bool first = true;

        while (current != nullptr && current->value != val)
        {
            if (!first)
                ss << " ";
            ss << current->value;
            first = false;

            if (val < current->value)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }

        if (current == nullptr)
        {
            return "[]";
        }

        return "[" + ss.str() + "]";
    }

    int whatlevelamI(T val) const
    {
        TreeNode *current = root;
        int level = 1;

        while (current != nullptr)
        {
            if (current->value == val)
            {
                return level;
            }

            if (val < current->value)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }

            level++;
        }

        return -1;
    }
};

#endif