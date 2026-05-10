#ifndef NODE_H
#define NODE_H

#include "Song.h"

class Node {
public:
	Node* left;
	Node* right;
	Song* song;

	Node();
	void BSTinsert(Node*& root, Song* s);
	void clearBST(Node*& root);
	void displayBST(Node* BST);
};

#endif
