#include "MemoryManager.h"

void initStatistics(Statistics& stats)
{
	stats.reads = stats.writes = 0;
	stats.k = 0;
	stats.hits = stats.pagefaults = 0;
}

bool Memory::search(int& position, const string& page) const
{
	//Anazitisi tou page sti mnimi me xrisi tou hashing
	list<Frame*>::iterator listPtr;
	const int i = hf(page);
	position = -1;
	if (searchList(listPtr, i, page))
	{
		position = (*listPtr)->getPosition();
		return true;
	}
	return false;
}

Memory::Memory(const int memorySize)
{
	int i = 0;
	memSize = memorySize;
	frames = new Frame*[memorySize]; //dimiourgia twn frames tis mnimis
	hashing = new list<Frame*>[memorySize]; //dimiourgia pinaka hashing
	if (frames == NULL || hashing == NULL) { perror("malloc"); exit(1); }
	while (i < memSize) //gia kathe frame
	{
		frames[i] = new Frame(i); //to arxikopoiw
		increase(&i);
	}
}

Memory::~Memory()
{
	unsigned int i = 0;
	while (i < memSize)
	{
		delete frames[i];
		frames[i] = NULL;
		increase(&i);
	}
	if (frames != NULL)
		delete[] frames;
	if (hashing != NULL)
		delete[] hashing;
}

bool Memory::searchList(list<Frame*>::iterator& res, const int i, const string& page) const {
	for (res = hashing[i].begin(); ; ++res) {
		if (res == hashing[i].end())
			return false;
		if (page == (**res).getPage())
			return true;
	}
	return false;
}

int Memory::findFirstFree(const Statistics *s, const int first) const {
	int end, start;
	const int not_found = -1;
	if (first == 0) //an psaxnoume sto prwto miso tis mnimis
	{
		end = s->k;
		start = 0;
	}
	else if (first) //an psaxnoume sto deutero miso tis mnimis
	{
		start = s->k;
		end = start + start;
	}
	while(start < end)
	{
		if (frames[start]->getPage().size() == 0)
			return start;
		increase(&start);
	}
	return not_found; //den vrikame keni thesi
}

void Memory::resetPosition(Statistics *s, const int position) const {
	int i = 0;
	if (frames[position]->getDirty()) //an i selida einai dirty
		increase(&s->writes);

	const string p = frames[position]->getPage();
	i = hf(p);
	list<Frame*>::iterator ptr;
	searchList(ptr, i, frames[position]->getPage()); //vriskw ti selida
	if (ptr == hashing[i].end())
		return;
	if (position < 0)
		return;
	frames[position]->resetPage(); //svinoume ti selida apo ti mnimi
	hashing[i].erase(ptr); //svinoume ti selida apo to hashing
}

void Memory::putOnMem(const int first, string page, int& pos, Statistics *s) const {
	pos = -1;
	pos = findFirstFree(s, first); //vriskw ti thesi sti mnimi pou tha mpei
	if (pos == -1) //an de vrikame thesi
	{
		cout << "No free space in memory" << endl;
		return;
	}
	if (pos >= 0)
	{
		const int i = hf(page);
		if (i >= 0)
		{
			increase(&s->reads);
			frames[pos]->setPage(page); //vazw to page sti mnimi
			hashing[i].push_back(frames[pos]); //vazw ti thesi sto hashing			
		}
	}
}

void Memory::clearPositions(const int first, Statistics *s) const
{
	int i = first == 1 ? s->k : 0;
	if (first)
		while (i < 2*s->k)
		{
			resetPosition(s, i);
			increase(&i);
		}
	else
		while (i < s->k)
		{
			resetPosition(s, i);		
			increase(&i);
		}
}

void Memory::print(const bool last) const {
	int i = 0;
	if (last)
		cout << "Last step memory values\n";

	cout << "Hashing:" << endl;

	while (i < memSize)
	{
		auto it = hashing[i].begin();
		cout << i << ":\t";		
		for (; it != hashing[i].end(); ++it)
		{
			cout << (*it)->getPage() << " (" << (*it)->getPosition() << ")";
			cout << " --> ";
		}
		i+=1;
		cout << "NULL" << endl;
	}
	
	cout << "Memory:" << endl;
	i = 0;
	while (i < memSize) {
		frames[i]->printFrame();
		increase(&i);
	}
	cout << endl;
	
}

int Memory::hf(const string& page) const
{
	int len = page.length(), sum = 0;
	decrease(&len);
	while (len != 0)
	{
		sum = sum + page.c_str()[len];
		decrease(&len);
	}
	return sum % memSize;
}

void increase(int* n) {
	*n += 1;
}

void increase(unsigned* n) {
	*n += 1;
}

void decrease(int* n) {
	*n -= 1;
}