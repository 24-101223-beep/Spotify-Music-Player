#include "DLLNode.h"
#include <iostream>
using namespace std;

DLLNode::DLLNode() {
	next = prev = nullptr;
	song = nullptr;
}

DLLNode::DLLNode(Song* s, DLLNode* p, DLLNode* n) {
	song = s;
	prev = p;
	next = n;
}

void DLLNode::setNext(DLLNode* n) { next = n; }
void DLLNode::setPrev(DLLNode* p) { prev = p; }

Song* DLLNode::getSong() { return song; }
DLLNode* DLLNode::getNext() { return next; }
DLLNode* DLLNode::getPrev() { return prev; }

void DLLNode::display() {
	if (song) {
		cout << "Song: \"" << song->getname()
			<< "\" by " << song->getartist()
			<< " ID:" << song->getid() << endl;
	}
	else {
		cout << "Empty (no song)" << endl;
	}
}
