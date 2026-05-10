#include "Allsongs.h"
#include "glopal.h"
#include <iostream>
using namespace std;

Allsongs::Allsongs() {

	Headofsongs = new DoubleLinkedList();
	HeadrencentlyPlayed = new DoubleLinkedList();

	Headofsongs->AddSong(new Song("blinding lights", "the weeknd", 1));
	Headofsongs->AddSong(new Song("shape of you", "ed sheeren", 5));
	Headofsongs->AddSong(new Song("believer", "imagine dragons", 0));
	Headofsongs->AddSong(new Song("havana", "camila cabello", 3));
	Headofsongs->AddSong(new Song("counting tsars", "onerepublic", 7));
	Headofsongs->AddSong(new Song("Fe Youm w Leila", "Warda El Gazairia", 2));
	Headofsongs->AddSong(new Song("Tamally Ma'ak", "Amr Diab", 4));
	Headofsongs->AddSong(new Song("Kan Ya Makan", "Myada Elhenawy", 4));
}

Allsongs::~Allsongs() {}

Song* Allsongs::getSongbyid(int id) {
	if (!Headofsongs) {
		cout << "No available songs" << endl;
		return NULL;
	}

	DLLNode* temp = Headofsongs->gethead();
	while (true) {
		if (temp->getSong()->getid() == id) {
			return temp->getSong();
		}
		temp = temp->getNext();
		if (temp == Headofsongs->gethead()) break;
	}

	cout << "ID is not found " << endl;
	return NULL;
}

void Allsongs::displaysongs() {
	if (!Headofsongs || !Headofsongs->gethead()) return;

	DLLNode* temp = Headofsongs->gethead();
	while (true) {
		temp->getSong()->displaysong();
		temp = temp->getNext();
		if (temp == Headofsongs->gethead()) break;
	}
}

void Allsongs::sortbymostplayed() {
	if (!Headofsongs) return;

	DLLNode* temp = Headofsongs->gethead();
	int total = 0;

	while (true) {
		total++;
		temp->getSong()->flag = 0;
		temp = temp->getNext();
		if (temp == Headofsongs->gethead()) break;
	}

	Song* tempofsong = nullptr;
	int count = -1;

	for (int i = 0; i < total; i++) {
		DLLNode* temp2 = Headofsongs->gethead();
		while (true) {
			if (temp2->getSong()->flag != -1 &&
				temp2->getSong()->mostcount > count) {
				count = temp2->getSong()->mostcount;
				tempofsong = temp2->getSong();
			}
			temp2 = temp2->getNext();
			if (temp2 == Headofsongs->gethead()) break;
		}

		sortqueue.push(tempofsong);
		tempofsong->displaysong();
		tempofsong->flag = -1;
		count = -1;
	}
}

void Allsongs::sortrecentplayed() {
	while (!sortqueue.empty()) sortqueue.pop();

	if (!Headofsongs) return;

	DLLNode* temp = Headofsongs->gethead();
	int total = 0;

	while (true) {
		total++;
		temp->getSong()->flag = 0;
		temp = temp->getNext();
		if (temp == Headofsongs->gethead()) break;
	}

	Song* tempofsong = nullptr;
	int count = -1;

	for (int i = 0; i < total; i++) {
		DLLNode* temp2 = Headofsongs->gethead();
		while (true) {
			if (temp2->getSong()->flag != -1 &&
				temp2->getSong()->recentlyplayed > count) {
				count = temp2->getSong()->recentlyplayed;
				tempofsong = temp2->getSong();
			}
			temp2 = temp2->getNext();
			if (temp2 == Headofsongs->gethead()) break;
		}

		sortqueue.push(tempofsong);
		tempofsong->displaysong();
		tempofsong->flag = -1;
		count = -1;
	}
}

void Allsongs::recentlyplayed(Song* song) {
	HeadrencentlyPlayed->AddSong(song);
}

void Allsongs::playbyid(int id) {
	Song* temp = getSongbyid(id);
	if (!temp) return;

	DLLNode* node = Headofsongs->gethead();
	while (true) {
		if (node->getSong() == temp) {
			recentlyplayed(temp);
			play(node);
			return;
		}
		node = node->getNext();
		if (node == Headofsongs->gethead()) break;
	}
}

void Allsongs::play(DLLNode* played) {
	played->getSong()->recentlyplayed = recent_counter++;
	played->getSong()->mostcount += 1;

	cout << "Now playing " << played->getSong()->getname() << endl;
	cout << "DO YOU WANT PLAY NEXT OR PREV 'N,P' " << endl;

	char choice;
	cin >> choice;

	if (choice == 'n' || choice == 'N') {
		play(played->getNext());
	}
	else if (choice == 'p' || choice == 'P') {
		play(played->getPrev());
	}
}

void Allsongs::searchbyName(string songname) {
	if (BST) BST->clearBST(BST);

	DLLNode* temp = Headofsongs->gethead();
	bool found = false;
	songname = strtolower(songname);

	cout << "Search results for \"" << songname << "\":" << endl;

	while (temp->getNext() != Headofsongs->gethead()) {
		string tempsong = strtolower(temp->getSong()->getname());
		int namePos = tempsong.find(songname);

		if (namePos < tempsong.length()) {
			BST->BSTinsert(BST, temp->getSong());
			found = true;
		}
		temp = temp->getNext();
	}

	if (!found) cout << "No songs found" << endl;
	else BST->displayBST(BST);

	SearchHistory.push(songname);
}

void Allsongs::searchbyArtist(string artistname) {
	if (BST) BST->clearBST(BST);

	DLLNode* temp = Headofsongs->gethead();
	bool found = false;
	artistname = strtolower(artistname);

	cout << "Search results for \"" << artistname << "\":" << endl;

	while (temp->getNext() != Headofsongs->gethead()) {
		string tempartist = strtolower(temp->getSong()->getartist());
		int namePos = tempartist.find(artistname);

		if (namePos < tempartist.length()) {
			BST->BSTinsert(BST, temp->getSong());
			found = true;
		}
		temp = temp->getNext();
	}

	if (!found) cout << "No songs found" << endl;
	else BST->displayBST(BST);

	SearchHistory.push(artistname);
}

void Allsongs::DisplaySearchHistory() {
	stack<string> temp = SearchHistory;
	if (temp.empty()) {
		cout << "your Search History is Empty.";
		return;
	}

	while (!temp.empty()) {
		cout << temp.top() << endl;
		temp.pop();
	}
}
