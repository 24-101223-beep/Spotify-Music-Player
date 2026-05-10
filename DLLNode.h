#ifndef DLLNODE_H
#define DLLNODE_H

#include "Song.h"

class DLLNode {
private:
	DLLNode* next;
	DLLNode* prev;
	Song* song;

public:
	DLLNode();
	DLLNode(Song* s, DLLNode* p, DLLNode* n);

	void setNext(DLLNode* n);
	void setPrev(DLLNode* p);

	Song* getSong();
	DLLNode* getNext();
	DLLNode* getPrev();

	void display();
};

#endif
