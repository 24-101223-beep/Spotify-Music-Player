#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "Allsongs.h"

class Playlist {
private:
	string Nameplaylist;
	Node* songsBST;
	int countofsongs = 0;
	Allsongs* song;
	DoubleLinkedList* head = NULL;

public:
	int countofshuffle = 0;

	Playlist();
	Playlist(Allsongs* s);

	void createplaylist(string name);
	string getnameofplaylist();

	void addSong(int songId);
	void shufflle();

	void DispalyEntirePlaylist();
	void DisplayTotalnum();

	void deleteSong(int songID);
	void deletePlaylist();

	void preorder(Node* songs);
	void postorder(Node* songs);
	void inorder(Node* songs);
	int BSTshuffle();
};

#endif
