#ifndef ALLSONGS_H
#define ALLSONGS_H

#include <queue>
#include <stack>
#include "DoubleLinkedList.h"
#include "Node.h"

class Allsongs {
	DoubleLinkedList* Headofsongs;
	DoubleLinkedList* HeadrencentlyPlayed;

public:
	int recent_counter = 1;
	queue<Song*> sortqueue;
	Node* BST = NULL;
	stack<string> SearchHistory;

	Allsongs();
	~Allsongs();

	Song* getSongbyid(int id);
	void displaysongs();
	void sortbymostplayed();
	void sortrecentplayed();
	void displaysortqueue();

	void recentlyplayed(Song* song);
	void playbyid(int id);
	void play(DLLNode* played);

	void searchbyName(string songname);
	void searchbyArtist(string artistname);
	void DisplaySearchHistory();
};

#endif
