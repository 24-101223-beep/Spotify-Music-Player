#include "glopal.h"
#include <cctype>

int idcounter = 100;

string strtolower(string str) {
	for (int i = 0; i < str.size(); i++) {
		str[i] = tolower(str[i]);
	}
	return str;
}

int getplaylist(Playlist* p[], int size) {
	if (size == 0) {
		cout << " no playlists here " << endl;
		return 0;
	}
	for (int i = 0; i < size; i++) {
		cout << i << "- " << p[i]->getnameofplaylist() << endl;
	}
	return 1;
}
