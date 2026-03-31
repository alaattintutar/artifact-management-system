#include "RedBlackTree.h"

RedBlackTree::RedBlackTree()
    : root(nullptr)
{
}

RedBlackTree::~RedBlackTree()
{
    clear();
}

void RedBlackTree::clear()
{
    clear(root);
    root = nullptr;
}

void RedBlackTree::clear(ResearcherNode *node)
{
    //TODO:
    if (node != nullptr) {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

ResearcherNode *RedBlackTree::findResearcher(const std::string &fullName) const
{
    return find(root, fullName);
}

ResearcherNode *RedBlackTree::find(ResearcherNode *node, const std::string &fullName) const
{

//TODO: search and find researcher by name
    if (node == nullptr)
        return nullptr;
    if (fullName == node->data.fullName) {
        return node;
    }
    if (fullName < node->data.fullName) {
        return find(node->left, fullName);
    }
    return find(node->right, fullName);
}

bool RedBlackTree::insertResearcher(const Researcher &researcher)
{
    //attempt to insert, return true if success, false otherwise
    ResearcherNode *node = new ResearcherNode(researcher);

    if (researcher.capacity > 0) {
        node->data.assignedArtifacts = new int[researcher.capacity];

        for (int i = 0; i < researcher.numAssigned; i++) {
            node->data.assignedArtifacts[i] = researcher.assignedArtifacts[i];
        }
    } else {
        node->data.assignedArtifacts = nullptr;
    }

    if (root == nullptr) {
        root = node;
        root->color = BLACK;
        return true;
    }

    bool inserted = false;
    bstInsert(root, node, inserted);

    if (!inserted) {
        delete node;
        return false;
    }

    insertFixup(node);
    return true;
}

ResearcherNode *RedBlackTree::bstInsert(ResearcherNode *current, ResearcherNode *node, bool &inserted)
{
    // TODO:
    // 1) Standard BST insert by node->data.fullName.
    // 2) If tree is empty, node becomes root (set inserted = true).
    // 3) If name already exists, inserted = false and return current without inserting.
    // 4) Otherwise insert and set inserted = true.
    // 5) Do not modify colors here (node->color already RED).
    if (node->data.fullName == current->data.fullName) {
        inserted = false;
        return current;
    }
    if (node->data.fullName < current->data.fullName) {
        if (current->left == nullptr) {
            current->left = node;
            node->parent = current;
            inserted = true;
        } else {
            bstInsert(current->left, node, inserted);
        }
    } else {
        if (current->right == nullptr) {
            current->right = node;
            node->parent = current;
            inserted = true;
        } else {
            bstInsert(current->right, node, inserted);
        }
    }
    return current;
}

void RedBlackTree::insertFixup(ResearcherNode *node)
{
    // TODO: Standard Red-Black insertion fixup.
    // While parent is RED, handle cases based on uncle's color and position.
    // Ensure root becomes BLACK at the end.
    while (node != root && node->parent->color == RED) {
        ResearcherNode *parent = node->parent;
        ResearcherNode *grandparent = parent->parent;

        if (parent == grandparent->left) {
            ResearcherNode *uncle = grandparent->right;

            if (uncle != nullptr && uncle->color == RED) {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            }
            else {
                if (node == parent->right) {
                    node = parent;
                    rotateLeft(node);
                    parent = node->parent;
                }
                parent->color = BLACK;
                grandparent->color = RED;
                rotateRight(grandparent);
            }
        }
        else {
            ResearcherNode *uncle = grandparent->left;
            if (uncle != nullptr && uncle->color == RED) {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            }
            else {
                if (node == parent->left) {
                    node = parent;
                    rotateRight(node);
                    parent = node->parent;
                }
                parent->color = BLACK;
                grandparent->color = RED;
                rotateLeft(grandparent);
            }
        }
    }
    root->color = BLACK;
}

bool RedBlackTree::removeResearcher(const std::string &fullName)
{
    // TODO:
    // 1) Find node z with data.fullName == fullName.
    // 2) If not found, return false.
    // 3) Perform standard RBT delete:
    //    - Track original color of removed node.
    //    - If a black node is removed, call deleteFixup on the appropriate child.
    // 4) Free node memory.
    // 5) Return true.
    ResearcherNode *z = findResearcher(fullName);
    if (z == nullptr) {
        return false;
    }

    ResearcherNode *y = z;
    ResearcherNode *x = nullptr;
    ResearcherNode *xParent = nullptr;
    Color yColor = y->color;

    if (z->left == nullptr) {
        x = z->right;
        transplant(root, z, z->right);
        xParent = z->parent;
    }
    else if (z->right == nullptr) {
        x = z->left;
        transplant(root, z, z->left);
        xParent = z->parent;
    }
    else {
        y = minimum(z->right);
        yColor = y->color;
        x = y->right;

        if (y->parent == z) {
            xParent = y;
        }
        else {
            xParent = y->parent;
            transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    delete z;

    if (yColor == BLACK) {
        if (x != nullptr) {
            deleteFixup(x, x->parent);
        } else {
            deleteFixup(nullptr, xParent);
        }
    }

    return true;
}

void RedBlackTree::transplant(ResearcherNode*& root, ResearcherNode*& u, ResearcherNode*& v)
{
    if (u->parent == nullptr)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    if (v != nullptr)
        v->parent = u->parent;
}

void RedBlackTree::deleteFixup(ResearcherNode *node, ResearcherNode *parent)
{
    // TODO: Standard Red-Black deletion fixup.
    while (node != root && (node == nullptr || node->color == BLACK)) {
        if (node == parent->left) {
            ResearcherNode *sibling = parent->right;

            if (sibling->color == RED) {
                sibling->color = BLACK;
                parent->color = RED;
                rotateLeft(parent);
                sibling = parent->right;
            }

            if ((sibling->left == nullptr || sibling->left->color == BLACK) &&
                (sibling->right == nullptr || sibling->right->color == BLACK)) {
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            }
            else {
                if (sibling->right == nullptr || sibling->right->color == BLACK) {
                    if (sibling->left != nullptr) sibling->left->color = BLACK;
                    sibling->color = RED;
                    rotateRight(sibling);
                    sibling = parent->right;
                }
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->right != nullptr) sibling->right->color = BLACK;
                rotateLeft(parent);
                node = root;
            }
        }
        else {
            ResearcherNode *sibling = parent->left;

            if (sibling->color == RED) {
                sibling->color = BLACK;
                parent->color = RED;
                rotateRight(parent);
                sibling = parent->left;
            }

            if ((sibling->right == nullptr || sibling->right->color == BLACK) &&
                (sibling->left == nullptr || sibling->left->color == BLACK)) {
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            }
            else {
                if (sibling->left == nullptr || sibling->left->color == BLACK) {
                    if (sibling->right != nullptr) sibling->right->color = BLACK;
                    sibling->color = RED;
                    rotateLeft(sibling);
                    sibling = parent->left;
                }
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->left != nullptr) sibling->left->color = BLACK;
                rotateRight(parent);
                node = root;
            }
        }
    }
    if (node != nullptr) node->color = BLACK;
}



ResearcherNode *RedBlackTree::minimum(ResearcherNode *node) const
{
    // TODO: Return leftmost node in subtree.
    if (node == nullptr)
        return nullptr;
    while (node->left != nullptr)
        node = node->left;
    return node;
}

void RedBlackTree::rotateLeft(ResearcherNode *x)
{
    // TODO: Standard left rotation.
    ResearcherNode *y = x->right;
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

void RedBlackTree::rotateRight(ResearcherNode *y)
{
    // TODO: Standard right rotation.
    ResearcherNode *x = y->left;
    y->left = x->right;

    if (x->right != nullptr)
        x->right->parent = y;
    x->parent = y->parent;
    if (y->parent == nullptr)
        root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    x->right = y;
    y->parent = x;
}

int RedBlackTree::getResearcherCount() const
{
    return getResearcherCount(root);
}

int RedBlackTree::getResearcherCount(ResearcherNode *node) const
{
    // TODO: return size of subtree.
    if (node == nullptr) {
        return 0;
    }
    return getResearcherCount(node->left) + getResearcherCount(node->right) + 1;
}

int RedBlackTree::getTotalLoad() const
{
    return getTotalLoad(root);
}

int RedBlackTree::getTotalLoad(ResearcherNode *node) const
{
    // TODO: sum of data.numAssigned in subtree.
    if (node == nullptr) {
        return 0;
    }
    return node->data.numAssigned + getTotalLoad(node->left) + getTotalLoad(node->right);
}

void RedBlackTree::traversePreOrderForStats() const
{
    traversePreOrderForStats(root);
}

void RedBlackTree::traversePreOrderForStats(ResearcherNode *node) const
{
    // TODO:
    // Pre-order traversal (node, left, right).
    // Students will decide what exactly to print in PRINT_STATS.
    if (node == nullptr) {
        return;
    }

    std::cout << node->data.fullName << " " << node->data.capacity << " " << node->data.numAssigned << std::endl;

    traversePreOrderForStats(node->left);
    traversePreOrderForStats(node->right);
}
