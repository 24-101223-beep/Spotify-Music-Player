#include "Playlist.h"
#include <iostream>
using namespace std;

Playlist::Playlist() {
	songsBST = NULL;
}

Playlist::Playlist(Allsongs* s) {
	song = s;
	songsBST = NULL;
}

void Playlist::createplaylist(string name) {
	Nameplaylist = name;
	head = new DoubleLinkedList();
	countofsongs = 0;
	countofshuffle = 0;
}

string Playlist::getnameofplaylist() {
	return Nameplaylist;
}

void Playlist::addSong(int songId) {
	Song* s = song->getSongbyid(songId);
	if (!s) {
		cout << "Song with ID " << songId << " not found!" << endl;
		return;
	}

	head->AddSong(s);
	countofsongs++;

	cout << "#" << s->getname()
		<< " - by " << s->getartist()
		<< " is added to playlist : "
		<< Nameplaylist << endl;
}

int Playlist::BSTshuffle() {
	if (!head) {
		cout << "NO SONGS TO SHUFFLE " << endl;
		return 0;
	}

	songsBST->clearBST(songsBST);
	DLLNode* temp = head->gethead();

	while (temp) {
		songsBST->BSTinsert(songsBST, temp->getSong());
		temp = temp->getNext();
	}

	return 1;
}

void Playlist::preorder(Node* songs) {
	if (!songs) return;

	songs->song->displaysong();
	
	preorder(songs->left);
	preorder(songs->right);
}

void Playlist::postorder(Node* songs) {
	if (!songs) return;

	postorder(songs->left);
	postorder(songs->right);
	songs->song->displaysong();

}

void Playlist::inorder(Node* songs) {
	if (!songs) return;

	inorder(songs->left);
	songs->song->displaysong();
	
	inorder(songs->right);
}

void Playlist::shufflle() {
	int valid = BSTshuffle();
	if (valid == 0) return;

	if (countofshuffle > 2) countofshuffle = 0;

	if (countofshuffle == 0) {
		cout << "preorder: " << endl;
		preorder(songsBST);
	}
	else if (countofshuffle == 1) {
		cout << "postorder: " << endl;
		postorder(songsBST);
	}
	else {
		cout << "inorder: " << endl;
		inorder(songsBST);
	}

	countofshuffle++;
}

void Playlist::DispalyEntirePlaylist() {
	if (!head || !head->gethead()) return;

	cout << "Name of playlist is: " << Nameplaylist << endl;
	DLLNode* temp = head->gethead();

	while (true) {
		temp->getSong()->displaysong();
		temp = temp->getNext();
		if (temp == head->gethead()) break;
	}
}

void Playlist::deleteSong(int songID) {
	DLLNode* current = head->gethead();

	while (current && current->getSong()->getid() != songID) {
		current = current->getNext();
		if (current == head->gethead()) break;
	}

	if (!current || current->getSong()->getid() != songID) {
		cout << "Song doesn't exist" << endl;
		return;
	}

	if (current == head->gethead() && current == head->gettail()) {
		head->sethead(nullptr);
		head->settail(nullptr);
	}
	else if (current == head->gethead()) {
		head->sethead(current->getNext());
		head->gettail()->setNext(head->gethead());
		head->gethead()->setPrev(head->gettail());
	}
	else if (current == head->gettail()) {
		head->settail(current->getPrev());
		head->gettail()->setNext(head->gethead());
	}
	else {
		current->getPrev()->setNext(current->getNext());
		current->getNext()->setPrev(current->getPrev());
	}

	delete current;
	cout << "Song deleted successfully" << endl;
}

void Playlist::deletePlaylist() {
	DLLNode* current = head->gethead();

	while (current) {
		DLLNode* next = current->getNext();
		delete current;
		if (next == head->gethead()) break;
		current = next;
	}

	head->sethead(nullptr);
	head->settail(nullptr);
}
