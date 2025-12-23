#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class BinaryNode {
public:
    T data;
    BinaryNode* left;
    BinaryNode* right;

    BinaryNode(T val) : data(val), left(nullptr), right(nullptr) {}

    int size() const 
    {
        int count = 1;
        if (left)  count += left->size();
        if (right) count += right->size();
        return count;
    }
    int height() const
    {
        int lh = left ? left->height() : -1;
        int rh = right ? right->height() : -1;
        return 1 + max(lh, rh);
    }
    BinaryNode* front()
    {
        return left ? left->front() : this;
    }
    BinaryNode* back()
    {
        return right ? right->back() : this;
    }
    bool find(const T& key) const
    {
        if (key == data)
            return true;
        if (key < data && left)
            return left->find(key);
        if (key > data && right)
            return right->find(key);
        return false;
    }
    void insert(const T& key)
    {
        if (key == data)
            throw runtime_error("Duplicate values are not allowed in BST");

        if (key < data)
        {
            if (left)
                left->insert(key);
            else
                left = new BinaryNode(key);
        }
        else
        {
            if (right)
                right->insert(key);
            else
                right = new BinaryNode(key);
        }
    }
    BinaryNode* erase(const T& key)
    {
        if (key < data) 
        {
            if (!left)
                throw runtime_error("Element not found");
            left = left->erase(key);
        }
        else if (key > data)
        {
            if (!right)
                throw runtime_error("Element not found");
            right = right->erase(key);
        }
        else
        {
            if (!left && !right) {
                delete this;
                return nullptr;
            }
            else if (!left) {
                BinaryNode* temp = right;
                delete this;
                return temp;
            }
            else if (!right) {
                BinaryNode* temp = left;
                delete this;
                return temp;
            }
            else 
            {
                BinaryNode* successor = right->front();
                data = successor->data;
                right = right->erase(successor->data);
            }
        }
        return this;
    }
    void inorder() const
    {
        if (left) left->inorder();
        cout << data << " ";
        if (right) right->inorder();
    }
    void preorder() const 
    {
        cout << data << " ";
        if (left) left->preorder();
        if (right) right->preorder();
    }
    void postorder() const 
    {
        if (left) left->postorder();
        if (right) right->postorder();
        cout << data << " ";
    }
};

template <typename T>
class BinarySearchTree {
private:
    BinaryNode<T>* root;

public:
    BinarySearchTree() : root(nullptr) {}
    bool empty() const 
    {
        return root == nullptr;
    }
    int size() const
    {
        if (!root)
            throw runtime_error("Tree is empty");
        return root->size();
    }
    int height() const
    {
        if (!root)
            return -1;
        return root->height();
    }
    void insert(const T& key)
    {
        if (!root)
            root = new BinaryNode<T>(key);
        else
            root->insert(key);
    }
    bool find(const T& key) const
    {
        if (!root)
            throw runtime_error("Tree is empty");
        return root->find(key);
    }
    T minimum() const
    {
        if (!root)
            throw runtime_error("Tree is empty");
        return root->front()->data;
    }
    T maximum() const 
    {
        if (!root)
            throw runtime_error("Tree is empty");
        return root->back()->data;
    }
    void erase(const T& key)
    {
        if (!root)
            throw runtime_error("Tree is empty");
        root = root->erase(key);
    }
    void inorder() const 
    {
        if (!root)
            throw runtime_error("Tree is empty");
        root->inorder();
    }
    void preorder() const
    {
        if (!root)
            throw runtime_error("Tree is empty");
        root->preorder();
    }
    void postorder() const
    {
        if (!root)
            throw runtime_error("Tree is empty");
        root->postorder();
    }
};

int main() {
    try {
        BinarySearchTree<int> bst;

        bst.insert(50);
        bst.insert(30);
        bst.insert(70);
        bst.insert(20);
        bst.insert(40);
        bst.insert(60);
        bst.insert(80);

        cout << "Inorder: ";
        bst.inorder();

        cout << "\nPreorder: ";
        bst.preorder();

        cout << "\nPostorder: ";
        bst.postorder();

        cout << "\n\nSize: " << bst.size();
        cout << "\nHeight: " << bst.height();
        cout << "\nMinimum: " << bst.minimum();
        cout << "\nMaximum: " << bst.maximum();

        cout << "\n\nDeleting 50...\n";
        bst.erase(50);

        cout << "Inorder after deletion: ";
        bst.inorder();
    }
    catch (exception& e) {
        cout << "\nError: " << e.what();
    }
    return 0;
}