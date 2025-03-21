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
// Delete all nodes in the tree

    // Question from Class - Which Traversal Order should you use for this method?
    //   WARNING - using the wrong one will result in potential heap error.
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
 // Check if thisPos in a Leaf Node.
    //  Remember, tree nodes are inserted using the Prefix member of objPos

    // Algorithm Suggestion:
    // 1. if the node is NULL, just return false
    // 2. Otherwise, compare Prefix of the data of the current node
    //    against the Prefix of thisPos
    //      - If not equal, follow the BST search rules
    //      - If equal, check if the node is a leaf node

    // Remember, leaf nodes do not have children nodes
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
 // Print the entire tree content using **In-Order Traversal**

    // print in the format of Prefix + Number
    // e.g.  N30 P25 etc.

    // DO NOT use printObjPos() as it will mess up the game display.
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
    // Tree Height Calculation Algorithm 

    // 1. If thisNode is null, height is zero.

    // 2. Otherwise, recursively invoke getHeight for the left and right subtree, and save
    //    the returned heights.

    // 3. Compare the two returned heights, and return the larger one.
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
 // Recursive Level-Order Tree-Printing Algorithm 
    
    // 1. First check if at leaf node.  If yes, do not print anything

    // 2. Then, check if level is 1.  If yes, print the Prefix field only (specified in manual)

    // 3. Otherwise, invoke recursively printCurrentLevel for left subtree with one less level, then
    //                                                        right subtree with one less level
    //    "if I'm not at the level, keep on searching into the left and the right subtrees"

    // You may add other character formatting features to make the tree more readable.
    // (you will be asked to demo this feature during the lab demo!!)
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
// Interface to the Recursive Version of Level-Order Tree-Printing Algorithm 

    // 1. Get the height of the tree
    // 2. For each level (bounded by height), invoke the recursive tree-printing algorithm.

    // You may add other character formatting features to make the tree more readable.
    // (you will be asked to demo this feature during the lab demo!!)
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
// Check if thisPos in in the tree.
    //  Remember, tree nodes are inserted using the Prefix member of objPos

    // Algorithm Suggestion:
    // 1. if the node is NULL, just return false
    // 2. Otherwise, compare Prefix of the data of the current node
    //    against the Prefix of thisPos
    //      - If not equal, follow the BST search rules
    //      - If equal, return true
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
 // Insert objPos as a Node into the BST

    // Check Lecture Notes for general implementation
    //  Hint: Algorithm similar to isInTree.

    // Modification: 
    //   If the node is already in the tree (i.e. Prefix match found)
    //   Add the number member of thisPos to the number member of the objPos data at the node
    //   (DO NOT JUST IGNORE.  ADD NUMBERS!!)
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
	
// Find the node with the smallest prefix in the subtree from thisNode

    // Used as part of remove() algorithm

    // Check Lecture Notes for implementation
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

// Remove the node with matching prefix of thisPos from the subtree thisNode

    // *IMPORTANT* Check Lecture Notes for general implementation
    //  Remember the three removal case scenarios

    // Case 1 and 2 both can be handled with one algorithm (Lecture Notes)

    // Case 3 - Delete the node with 2 children
    //   You can use either methods (check lecture notes)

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

  // Determine whether any nodes in the tree has the NUMBER field of objPos data member greater than numThreshold

    // WARNING - this one is not as straightforward.

    // Algorithm Suggestion
    //  1. If tree empty, just return false
    //  2. Recursively check if the any number on the LEFT subtree is greater than numThreshold
    //  3. Recursively check if the any number on the RIGHT subtree is greater than numThreshold
    //  4. Then, check if the number field of the objPos data in the current node is greater than numThreshold
    //  5. If any of the results from item 2, 3, and 4 is TRUE, return true.
    //     Otherwise, return false.

    // HINT:  If you do this right, the algorithm is less than 10 lines.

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
