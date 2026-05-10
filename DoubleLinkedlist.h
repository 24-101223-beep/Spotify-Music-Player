#ifndef DOUBLELINKEDLIST_H
#define DOUBLELINKEDLIST_H

#include "DLLNode.h"

class DoubleLinkedList {
private:
	DLLNode* Head;
	DLLNode* tail;

public:
	DoubleLinkedList();

	void sethead(DLLNode* h);
	void settail(DLLNode* t);

	DLLNode* gethead() const;
	DLLNode* gettail() const;

	void AddSong(Song* song);
};

#endif
