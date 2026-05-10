#include "DoubleLinkedList.h"

DoubleLinkedList::DoubleLinkedList() {
	Head = nullptr;
	tail = nullptr;
}

void DoubleLinkedList::sethead(DLLNode* h) { Head = h; }
void DoubleLinkedList::settail(DLLNode* t) { tail = t; }

DLLNode* DoubleLinkedList::gethead() const { return Head; }
DLLNode* DoubleLinkedList::gettail() const { return tail; }

void DoubleLinkedList::AddSong(Song* song) {
	if (Head == nullptr) {
		Head = new DLLNode(song, nullptr, nullptr);
		Head->setNext(Head);
		Head->setPrev(Head);
		tail = Head;
	}
	else {
		DLLNode* node = new DLLNode(song, tail, Head);
		tail->setNext(node);
		Head->setPrev(node);
		tail = node;
	}
}
