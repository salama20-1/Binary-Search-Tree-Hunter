#include "objPosBST.h"

#include <iostream>
using namespace std;

objPosBST::objPosBST()
{
    // Constructor: Initialize an empty tree
    root = nullptr;
}

objPosBST::~objPosBST()
{
    // Destructor: Free all nodes in the tree
    deleteTree();
    root = nullptr;
}

void objPosBST::deleteTree(const TNode* currentNode)
{
    // Recursively delete all nodes in the tree using post-order traversal
    if (currentNode != nullptr)
    {
        deleteTree(currentNode->left);
        deleteTree(currentNode->right);
        delete currentNode;
    }
}

void objPosBST::deleteTree()
{
    // Public interface to delete all nodes
    deleteTree(root);
    root = nullptr;
}

bool objPosBST::isEmptyTree() const
{
    // Check if the tree is empty
    return root == nullptr;
}

bool objPosBST::isLeaf(const objPos &target, const TNode* currentNode) const
{
    // Check if the given target exists as a leaf node
    if (currentNode == nullptr)
    {
        return false;
    }
    if (target.getPF() < currentNode->data.getPF())
    {
        return isLeaf(target, currentNode->left);
    }
    else if (target.getPF() > currentNode->data.getPF())
    {
        return isLeaf(target, currentNode->right);
    }
    else
    {
        // If the node has no children, it's a leaf node
        return (currentNode->left == nullptr && currentNode->right == nullptr);
    }
}

bool objPosBST::isLeaf(const objPos &target) const
{
    return isLeaf(target, root);
}

void objPosBST::printTree(const TNode* currentNode) const
{
    // Print tree content using in-order traversal
    if (currentNode == nullptr)
    {
        return;
    }
    printTree(currentNode->left);
    cout << currentNode->data.getPF() << currentNode->data.getNum() << " ";
    printTree(currentNode->right);
}

void objPosBST::printTree() const
{
    // Public interface for printing the tree
    if (root == nullptr)
    {
        cout << "[Empty]";
        return;
    }
    printTree(root);
}

int objPosBST::getHeight(const TNode* currentNode) const
{
    // Recursively calculate the height of the tree
    if (currentNode == nullptr)
    {
        return 0;
    }
    int leftHeight = getHeight(currentNode->left);
    int rightHeight = getHeight(currentNode->right);
    return max(leftHeight, rightHeight) + 1;
}

void objPosBST::printCurrentLevel(const TNode* currentNode, const int level) const
{
    // Print nodes at a specific level using recursion
    if (currentNode == nullptr)
    {
        return;
    }
    if (level == 1)
    {
        cout << currentNode->data.getPF() << " ";
    }
    else
    {
        printCurrentLevel(currentNode->left, level - 1);
        printCurrentLevel(currentNode->right, level - 1);
    }
}

void objPosBST::printTreeLevel() const
{
    // Print tree level by level
    int treeHeight = getHeight(root);
    for (int level = 1; level <= treeHeight; ++level)
    {
        printCurrentLevel(root, level);
        cout << endl;
    }
}

bool objPosBST::isInTree(const objPos& target, const TNode* currentNode) const
{
    // Check if target exists in the tree
    if (currentNode == nullptr)
    {
        return false;
    }
    if (target.getPF() < currentNode->data.getPF())
    {
        return isInTree(target, currentNode->left);
    }
    else if (target.getPF() > currentNode->data.getPF())
    {
        return isInTree(target, currentNode->right);
    }
    return true;
}

bool objPosBST::isInTree(const objPos &target) const
{
    return isInTree(target, root);
}

void objPosBST::insert(const objPos &newData, TNode* &currentNode)
{
    // Insert newData into the BST
    if (currentNode == nullptr)
    {
        currentNode = new TNode(newData);
    }
    else if (newData.getPF() < currentNode->data.getPF())
    {
        insert(newData, currentNode->left);
    }
    else if (newData.getPF() > currentNode->data.getPF())
    {
        insert(newData, currentNode->right);
    }
    else
    {
        currentNode->data.setNum(currentNode->data.getNum() + newData.getNum());
    }
}

void objPosBST::insert(const objPos &newData)
{
    insert(newData, root);
}

const TNode* objPosBST::findMin(const TNode* currentNode) const
{
    // Find the node with the smallest prefix in the subtree
    if (currentNode == nullptr)
    {
        return nullptr;
    }
    while (currentNode->left != nullptr)
    {
        currentNode = currentNode->left;
    }
    return currentNode;
}

void objPosBST::remove(const objPos &target, TNode* &currentNode)
{
    // Remove node with matching prefix
    if (currentNode == nullptr)
    {
        return;
    }
    if (target.getPF() < currentNode->data.getPF())
    {
        remove(target, currentNode->left);
    }
    else if (target.getPF() > currentNode->data.getPF())
    {
        remove(target, currentNode->right);
    }
    else if (currentNode->left != nullptr && currentNode->right != nullptr)
    {
        currentNode->data = findMin(currentNode->right)->data;
        remove(currentNode->data, currentNode->right);
    }
    else
    {
        TNode* oldNode = currentNode;
        currentNode = (currentNode->left != nullptr) ? currentNode->left : currentNode->right;
        delete oldNode;
    }
}

void objPosBST::remove(const objPos &target)
{
    remove(target, root);
}

bool objPosBST::findGreater(const int threshold, const TNode* currentNode) const
{
    // Check if any node's number field exceeds the threshold
    if (currentNode == nullptr)
    {
        return false;
    }
    return findGreater(threshold, currentNode->left) ||
           findGreater(threshold, currentNode->right) ||
           (currentNode->data.getNum() > threshold);
}

bool objPosBST::findGreater(const int threshold) const
{
    return findGreater(threshold, root);
}
