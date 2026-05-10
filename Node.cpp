#include "Node.h"
#include "glopal.h"

Node::Node() {
	left = NULL;
	right = NULL;
}

void Node::BSTinsert(Node*& root, Song* s) {
	if (!root) {
		root = new Node();
		root->song = s;
	}
	else if (strtolower(s->getname()) < strtolower(root->song->getname())) {
		BSTinsert(root->left, s);
	}
	else {
		BSTinsert(root->right, s);
	}
}

void Node::clearBST(Node*& root) {
	if (!root) return;
	clearBST(root->left);
	clearBST(root->right);
	delete root;
	root = NULL;
}

void Node::displayBST(Node* BST) {
	if (!BST) return;
	displayBST(BST->left);
	BST->song->displaysong();
	displayBST(BST->right);
}
