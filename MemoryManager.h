#ifndef MEMORYMANAGER_H
#define MEMORYMANAGER_H

#include <iostream>
#include <cstdlib>
#include <string>
#include <list>
using namespace std;

struct Statistics
{
	int writes, reads;
	int pagefaults, hits;
	int k;
};

void initStatistics(Statistics&);
void increase(unsigned* n);
void increase(int* n);
void decrease(int* n);

class Frame
{
	int position;
	string page;
	bool dirty;
public:
	explicit Frame(const int pos) : position(pos), dirty(false){ }
	void resetDirty() { dirty = false; }
	string getPage() { return page; }
	bool& getDirty() { return dirty; }
	void setPage(const string &newPage) { page = newPage; }
	int& getPosition() { return position; }
	void resetPage() { resetDirty(); page.clear(); }
	void makeDirty() { dirty = true; }
	void printFrame() const {
		if (position < 0)
			return;
		cout << position << ":\t";
		const string p = page.size() < 1 ? "[empty]" : page;
		cout << p << "\t";
		const string d = dirty ? "edited" : "";
		cout << d;
		cout << "\n";
	}
};

class Memory
{
	int memSize;
	list<Frame*> *hashing;
	Frame** frames;
public:
	explicit Memory(int memorySize);
	bool search(int&, const string&) const;
	bool searchList(list<Frame*>::iterator& res, int i, const string& page) const;
	~Memory();
	int findFirstFree(const Statistics*, int) const;
	void makeDirty(const int i) const { if (i < memSize && i >= 0) frames[i]->makeDirty(); }
	void resetPosition(Statistics*, int) const;
	void putOnMem(int first, string page, int& pos, Statistics *s) const;
	void clearPositions(int first, Statistics *s) const;
	void print(bool) const;
	int hf(const string& page) const;
};

#endif
