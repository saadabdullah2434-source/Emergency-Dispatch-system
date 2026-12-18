#include "AVLTree.h"

AVLTree::AVLTree()
{
    root = NULL;
    count = 0;
}

AVLTree::~AVLTree()
{
    deleteAll(root);
}

void AVLTree::deleteAll(AVLNode* node)
{
    if (node == NULL)
        return;
    deleteAll(node->left);
    deleteAll(node->right);
    delete node;
}

// true if a is more critical than b (equal score: earlier ID wins)
bool AVLTree::higher(Patient a, Patient b)
{
    if (a.score != b.score)
        return a.score > b.score;
    return a.id < b.id;
}

int AVLTree::getHeight(AVLNode* node)
{
    if (node == NULL)
        return 0;
    return node->height;
}

void AVLTree::updateHeight(AVLNode* node)
{
    int l = getHeight(node->left);
    int r = getHeight(node->right);
    if (l > r)
        node->height = l + 1;
    else
        node->height = r + 1;
}

AVLNode* AVLTree::rotateRight(AVLNode* y)
{
    AVLNode* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x)
{
    AVLNode* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLNode* AVLTree::balance(AVLNode* node)
{
    updateHeight(node);
    int bf = getHeight(node->left) - getHeight(node->right);

    if (bf > 1)   // left heavy
    {
        if (getHeight(node->left->left) < getHeight(node->left->right))
            node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bf < -1)  // right heavy
    {
        if (getHeight(node->right->right) < getHeight(node->right->left))
            node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

AVLNode* AVLTree::insertNode(AVLNode* node, Patient p)
{
    if (node == NULL)
    {
        AVLNode* n = new AVLNode;
        n->data = p;
        n->left = NULL;
        n->right = NULL;
        n->height = 1;
        return n;
    }

    if (higher(p, node->data))
        node->right = insertNode(node->right, p);
    else
        node->left = insertNode(node->left, p);

    return balance(node);
}

// removes the right-most node (highest priority)
AVLNode* AVLTree::removeMaxNode(AVLNode* node, Patient& result)
{
    if (node->right == NULL)
    {
        result = node->data;
        AVLNode* leftChild = node->left;
        delete node;
        return leftChild;
    }
    node->right = removeMaxNode(node->right, result);
    return balance(node);
}

void AVLTree::insert(Patient p)
{
    root = insertNode(root, p);
    count++;
}

bool AVLTree::peekMax(Patient& p)
{
    if (root == NULL)
        return false;
    AVLNode* cur = root;
    while (cur->right != NULL)
        cur = cur->right;
    p = cur->data;
    return true;
}

bool AVLTree::removeMax(Patient& p)
{
    if (root == NULL)
        return false;
    root = removeMaxNode(root, p);
    count--;
    return true;
}

int AVLTree::size()
{
    return count;
}

// right, node, left = highest score first
void AVLTree::showNode(AVLNode* node, int& rank)
{
    if (node == NULL)
        return;
    showNode(node->right, rank);
    cout << "  #" << rank << "  ID " << node->data.id << "  " << node->data.name
         << "  score " << node->data.score << "  needs "
         << node->data.spec << endl;
    rank++;
    showNode(node->left, rank);
}

void AVLTree::showRanked()
{
    if (root == NULL)
    {
        cout << "  Ranked board is empty." << endl;
        return;
    }
    int rank = 1;
    showNode(root, rank);
}
