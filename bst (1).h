#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include <iostream>
#include <string>
#include "airport.h"
using namespace std;

typedef struct node* nodeAdr;

struct node {
    int keyHoursMinutes;
    string codeDestination;
    string codeAirline;
    string destiny;
    int capacity;

    node* left;
    node* right;
};

void createBST(nodeAdr &root);
node* createNewNode(int keyHoursMinutes, string codeDestination, string codeAirline, string destiny, int capacity);
void insertNode(nodeAdr &root, node* newNode);
node* findNode(nodeAdr root, int keyHoursMinutes);
void deleteNode(nodeAdr &root, int keyHoursMinutes);
bool deleteNode(nodeAdr &root, int keyHoursMinutes, string codeAirline, string codeDestination);
void displayInOrder(nodeAdr root);
void displayPreOrder(nodeAdr root);
void displayPostOrder(nodeAdr root);
node* findMinNode(nodeAdr root);
node* findMaxNode(nodeAdr root);
int height(nodeAdr root);
int countNodes(nodeAdr root);
void displayTree(nodeAdr root, int space);
void checkClash(nodeAdr root, int keyHoursMinutes, string codeDestination, string codeAirline, string destiny, bool &clashFound);

#endif // BST_H_INCLUDED
