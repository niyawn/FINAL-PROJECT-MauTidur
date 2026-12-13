#include "airport.h"
#include "bst.h"


void createBST(nodeAdr &root) {
    root = nullptr;
}

node* createNewNode(int keyHoursMinutes, string codeDestination, string codeAirline, string destiny, int capacity) {
    node* newNode = new node;
    newNode->keyHoursMinutes = keyHoursMinutes;
    newNode->codeDestination = codeDestination;
    newNode->codeAirline = codeAirline;
    newNode->destiny = destiny;
    newNode->capacity = capacity;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

void insertNode(nodeAdr &root, node* newNode) {
    if (newNode == nullptr) return;
    if (root == nullptr) {
        root = newNode;
    } else {
        if (newNode->keyHoursMinutes <= root->keyHoursMinutes) {
            insertNode(root->left, newNode);
        } else {
            insertNode(root->right, newNode);
        }
    }
}

node* findNode(nodeAdr root, int keyHoursMinutes) {
    if (root == nullptr || root->keyHoursMinutes == keyHoursMinutes) {
        return root;
    }
    if (keyHoursMinutes < root->keyHoursMinutes) {
        return findNode(root->left, keyHoursMinutes);
    }
    return findNode(root->right, keyHoursMinutes);
}

// Remove the current root of a subtree while preserving the BST ordering.
static void deleteCurrentNode(nodeAdr &root) {
    if (root->left == nullptr) {
        node* temp = root;
        root = root->right;
        delete temp;
    } else if (root->right == nullptr) {
        node* temp = root;
        root = root->left;
        delete temp;
    } else {
        // Use the largest node in the left subtree because duplicate keys
        // are inserted on the left. Unlink the exact predecessor node.
        nodeAdr* link = &root->left;
        while ((*link)->right != nullptr) {
            link = &(*link)->right;
        }
        node* temp = *link;
        root->keyHoursMinutes = temp->keyHoursMinutes;
        root->codeDestination = temp->codeDestination;
        root->codeAirline = temp->codeAirline;
        root->destiny = temp->destiny;
        root->capacity = temp->capacity;
        *link = temp->left;
        delete temp;
    }
}

// Original time-based operation, retained for the BST module tests.
void deleteNode(nodeAdr &root, int keyHoursMinutes) {
    if (root == nullptr) return;
    if (keyHoursMinutes < root->keyHoursMinutes) {
        deleteNode(root->left, keyHoursMinutes);
    } else if (keyHoursMinutes > root->keyHoursMinutes) {
        deleteNode(root->right, keyHoursMinutes);
    } else {
        deleteCurrentNode(root);
    }
}

// Delete a specific flight, even when several flights share the same time.
bool deleteNode(nodeAdr &root, int keyHoursMinutes, string codeAirline, string codeDestination) {
    if (root == nullptr) return false;

    if (keyHoursMinutes < root->keyHoursMinutes) {
        return deleteNode(root->left, keyHoursMinutes, codeAirline, codeDestination);
    } else if (keyHoursMinutes > root->keyHoursMinutes) {
        return deleteNode(root->right, keyHoursMinutes, codeAirline, codeDestination);
    } else if (root->codeAirline == codeAirline && root->codeDestination == codeDestination) {
        deleteCurrentNode(root);
        return true;
    } else {
        // The time matches but the flight does not. Equal keys go left.
        return deleteNode(root->left, keyHoursMinutes, codeAirline, codeDestination);
    }
}

void displayInOrder(nodeAdr root) {
    if (root != nullptr) {
        displayInOrder(root->left);
        cout << "Time: ";
        displayTimeInHoursAndMinutes(root->keyHoursMinutes);
        cout << " (" << root->keyHoursMinutes << " mins)"
             << ", Flight: " << root->codeDestination
             << ", Airline: " << root->codeAirline
             << ", Destiny: " << root->destiny
             << ", Capacity: " << root->capacity << endl;
        displayInOrder(root->right);
    }
}

void displayPreOrder(nodeAdr root) {
    if (root != nullptr) {
        cout << "Time: ";
        displayTimeInHoursAndMinutes(root->keyHoursMinutes);
        cout << " (" << root->keyHoursMinutes << " mins)"
             << ", Flight: " << root->codeDestination
             << ", Airline: " << root->codeAirline
             << ", Destiny: " << root->destiny
             << ", Capacity: " << root->capacity << endl;
        displayPreOrder(root->left);
        displayPreOrder(root->right);
    }
}

void displayPostOrder(nodeAdr root) {
    if (root != nullptr) {
        displayPostOrder(root->left);
        displayPostOrder(root->right);
        cout << "Time: ";
        displayTimeInHoursAndMinutes(root->keyHoursMinutes);
        cout << " (" << root->keyHoursMinutes << " mins)"
             << ", Flight: " << root->codeDestination
             << ", Airline: " << root->codeAirline
             << ", Destiny: " << root->destiny
             << ", Capacity: " << root->capacity << endl;
    }
}

node* findMinNode(nodeAdr root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

node* findMaxNode(nodeAdr root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->right != nullptr) {
        root = root->right;
    }
    return root;
}

int height(nodeAdr root) {
    if (root == nullptr) {
        return 0;
    }
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return max(leftHeight, rightHeight) + 1;
}

int countNodes(nodeAdr root) {
    if (root == nullptr) {
        return 0;
    }
    return countNodes(root->left) + countNodes(root->right) + 1;
}

void displayTree(nodeAdr root, int space) {
    if (root == nullptr) {
        return;
    }
    space += 10;
    displayTree(root->right, space);
    cout << endl;
    for (int i = 10; i < space; i++) {
        cout << " ";
    }
    cout << root->keyHoursMinutes << " (" << root->codeDestination << ")" << endl;
    displayTree(root->left, space);
}

void checkClash(nodeAdr root, int keyHoursMinutes, string codeDestination, string codeAirline, string destiny, bool &clashFound) {
    if (root == nullptr) {
        return;
    }
    if (abs(keyHoursMinutes - root->keyHoursMinutes) < 30) {
        clashFound = true;
        cout << "[WARNING] Potential schedule clash with " << root->codeDestination
             << " (" << root->codeAirline << " -> " << root->destiny << " at ";
        displayTimeInHoursAndMinutes(root->keyHoursMinutes);
        cout << ")." << endl;
    }
    checkClash(root->left, keyHoursMinutes, codeDestination, codeAirline, destiny, clashFound);
    checkClash(root->right, keyHoursMinutes, codeDestination, codeAirline, destiny, clashFound);
}