#include <iostream>
#include <iomanip>
#include <math.h>
#include <queue>
 
using namespace std;

/*
    1. Preorder, Inorder, Postorder traversals using numbers
    2. Tree common operations (insert, search, traverse, delete node)
    3. Tree traversals (preorder, inorder, postorder, level order)
    4. Identify mistakes in using recursion where it can be avoided (no need for insertion, no need for node deletion).
    5. Tree Complexity
    6. Applications
    7. What about Heap Data Structure (DSA)?

    Tree Traversal Source:    https://www.geeksforgeeks.org/tree-traversals-inorder-preorder-and-postorder/
    Insert Node Source:       https://www.javatpoint.com/insertion-in-binary-search-tree
    Delete Node Source:       https://www.interviewbit.com/blog/delete-node-from-binary-search-tree/
    Binary Tree Applications: https://www.geeksforgeeks.org/applications-advantages-and-disadvantages-of-binary-tree/
*/


struct Node {
    int data;
    Node *left;
    Node *right;
};


class BinaryTree {
    private:
        int height;
        Node *root;

        // method utilities
        void printTree(const vector<const Node*>&) const;
        void destroyTree(const Node *const);
         int calculateHeight() const;

    public:
        BinaryTree();
        ~BinaryTree();

        BinaryTree& insert(const int &);

        void display() const;

        void preorder(const Node *) const;    // Root -> Left -> Right 
        void inorder(const Node *) const;     // Left -> Root -> Right
        void postorder(const Node *) const;   // Left -> Right -> Root
        void preorder() const;
        void inorder() const;
        void postorder() const;

        void levelorder() const;

        bool search(const int &) const;
        void deleteNode(const int &);
};

/* Your Solution */
BinaryTree::BinaryTree() {
    root = nullptr;
    height = 0;
}

BinaryTree& BinaryTree::insert(const int& value) {

    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;

    if (root == nullptr) {
        root = newNode;
    } else {
    Node* current = root;
    Node* parent = nullptr;

    while (current != nullptr) {

        if (value < current->data) {
            parent = current;
            current = current->left;
        }
        else if (value > current->data) {
            parent = current;
            current = current->right;
        }
        else {
            delete newNode;
            return *this;
        }
    }

    // ADD YOUR CODE HERE
    if (value < parent->data) {
        parent->left = newNode;
    }
    else {
        parent->right = newNode;
    }
}
height = calculateHeight();
return *this;


}
bool BinaryTree::search(const int& value) const {

    const Node* current = root;

    while (current != nullptr) {

        if (value == current->data) {
            return true;
        }
        else if (value < current->data) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return false;
}
void BinaryTree::preorder(const Node* node) const {

    if (node == nullptr) {
        return;
    }

    cout << node->data << " -> ";

    preorder(node->left);
    preorder(node->right);
}
void BinaryTree::preorder() const {
    preorder(root);
}
void BinaryTree::inorder(const Node* node) const {

    if (node == nullptr) {
        return;
    }

    inorder(node->left);

    cout << node->data << " -> ";

    inorder(node->right);
}
void BinaryTree::inorder() const {
    inorder(root);
}
void BinaryTree::postorder(const Node* node) const {

    if (node == nullptr) {
        return;
    }

    postorder(node->left);
    postorder(node->right);

    cout << node->data << " -> ";
}
void BinaryTree::postorder() const {
    postorder(root);
}
void BinaryTree::levelorder() const {

    queue<const Node*> q;
    if (root == nullptr) {
    return;
}
q.push(root);

while (!q.empty()) {

    const Node* current = q.front();
    q.pop();

    cout << current->data << " -> ";

    if (current->left != nullptr) {
        q.push(current->left);
    }

    if (current->right != nullptr) {
        q.push(current->right);
    }
}

}
void BinaryTree::deleteNode(const int& value) {

    Node* current = root;
    Node* parent = nullptr;

    // Find the node to delete
    while (current != nullptr && current->data != value) {

        parent = current;

        if (value < current->data) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    // Value not found
    if (current == nullptr) {
        return;
    }

    // CASE 1: Node has no children (leaf)
    if (current->left == nullptr && current->right == nullptr) {

        if (parent == nullptr) {
            root = nullptr;
        }
        else if (parent->left == current) {
            parent->left = nullptr;
        }
        else {
            parent->right = nullptr;
        }

        cout << "Leaf Node: " << current->data << endl;
        delete current;
    }

    // CASE 2: Node has one child
    else if (current->left == nullptr || current->right == nullptr) {

        Node* child;

        if (current->left != nullptr) {
            child = current->left;
        }
        else {
            child = current->right;
        }

        if (parent == nullptr) {
            root = child;
        }
        else if (parent->left == current) {
            parent->left = child;
        }
        else {
            parent->right = child;
        }

        delete current;
    }

    // CASE 3: Node has two children
    else {

        Node* successorParent = current;
        Node* successor = current->right;

        // Find the smallest node in the right subtree
        while (successor->left != nullptr) {
            successorParent = successor;
            successor = successor->left;
        }

        // Copy successor's value into the node being deleted
        current->data = successor->data;

        // Remove the original successor node
        if (successorParent->left == successor) {
            successorParent->left = successor->right;
        }
        else {
            successorParent->right = successor->right;
        }

        delete successor;
    }
    height = calculateHeight();
}
void BinaryTree::destroyTree(const Node* const node) {

    if (node == nullptr) {
        return;
    }

    destroyTree(node->left);
    destroyTree(node->right);

    delete node;
}
BinaryTree::~BinaryTree() {
    destroyTree(root);
    root = nullptr;
}
int BinaryTree::calculateHeight() const {

    if (root == nullptr) {
        return 0;
    }

    queue<const Node*> q;
    q.push(root);

    int treeHeight = -1;
    while (!q.empty()) {

    int levelSize = q.size();
        treeHeight++;

        for (int i = 0; i < levelSize; i++) {

            const Node* current = q.front();
            q.pop();

            if (current->left != nullptr) {
                q.push(current->left);
            }

            if (current->right != nullptr) {
                q.push(current->right);
            }
        }
    }

    return treeHeight;
}
void BinaryTree::display() const {

    if (root == nullptr) {
        cout << "Tree is empty" << endl;
        return;
    }

    cout << "Tree height: " << height << endl << endl;

    vector<const Node*> nodes;
    nodes.push_back(root);

    printTree(nodes);
}
void BinaryTree::printTree(const vector<const Node*>& nodes) const {

    bool hasNode = false;

    // Check whether at least one valid node exists
    for (const Node* node : nodes) {
        if (node != nullptr) {
            hasNode = true;
            break;
        }
    }

    if (!hasNode) {
        return;
    }

    // Store nodes for the next level
    vector<const Node*> nextLevel;

    // Collect children of the current nodes
    for (const Node* node : nodes) {

        if (node != nullptr) {
            nextLevel.push_back(node->left);
            nextLevel.push_back(node->right);
        }
        else {
            nextLevel.push_back(nullptr);
            nextLevel.push_back(nullptr);
        }
    }
     int level = 0;
for (size_t n = nodes.size(); n > 1; n /= 2) {
    level++;
}

int slotWidth = 4 * (1 << (height - level));
     for (const Node* node : nodes) {

    if (node != nullptr) {
        cout << setw(slotWidth) << node->data;
    }
    else {
        cout << setw(slotWidth) << " ";
    }
}

cout << endl;
printTree(nextLevel);
}


int main() {

    BinaryTree tree = BinaryTree();

    cout << endl;
    tree.display();  

    // Ex-1: tree.insert(5).insert(3).insert(8).insert(6).insert(2).insert(4).insert(9).insert(7);
    // Ex-2: https://www.javatpoint.com/insertion-in-binary-search-tree
    tree.insert(50).insert(25).insert(75).insert(12).insert(30).insert(60).insert(85).insert(52).insert(70);
    // Ex-3: tree.insert(2).insert(1).insert(33).insert(0).insert(25).insert(40).insert(11).insert(34).insert(7).insert(12).insert(36).insert(13);

    cout << endl;
    tree.display();  
    cout << endl;

    cout << (tree.search(13) ? "[13 found]" : "[13 not found]") << endl << endl;

    tree.deleteNode(52);
    tree.deleteNode(70);

    cout << endl;
    tree.display();  
    cout << endl;

    // Tree traversals (preorder, inorder, postorder, levelorder)
    cout << "Preorder:   ";
    tree.preorder();
    cout << endl;

    cout << "Inorder:    ";
    tree.inorder();
    cout << endl;

    cout << "Postorder:  ";
    tree.postorder();
    cout << endl;

    cout << "Levelorder: " << endl;
    tree.levelorder();
    cout << endl;
  
  
  	/*
    	------------------------ Output	------------------------
        
        Tree is empty

        Tree height: 3

                            50

                     25             75

               12       30       60       85

                               52   70          

        [13 not found]

        Leaf Node: 52
        Leaf Node: 70

        Tree height: 2

                       50

                 25         75

             12     30     60     85

        Preorder:   50 -> 25 -> 12 -> 30 -> 75 -> 60 -> 85
        Inorder:    12 -> 25 -> 30 -> 50 -> 60 -> 75 -> 85
        Postorder:  12 -> 30 -> 25 -> 60 -> 85 -> 75 -> 50
        Levelorder: 
        Tree height: 2

                       50

                 25         75

             12     30     60     85

        [call of destructor]
         Delete: 12
         Delete: 30
         Delete: 25
         Delete: 60
         Delete: 85
         Delete: 75
         Delete: 50
    */

    return 0;
}