#include <iostream>
#include <fstream>
#include "MemoryManager.h"

#define FILE1  "gcc.trace"
#define FILE2  "bzip.trace"
#define INIT_K 1
#define READ "R"
#define WRITE "W"

using namespace std;

bool shouldPrint(const char p);

int main(const int argc, char** argv)
{
	if (argc != 5) //elegxos twn orismatwn tou xristi
	{
		cout << "Wrong input. Correct input is:\n"
			<< argv[0] << " memorySize K q maximum" << endl;
		cout << "Files bzip.trace and gcc.trace must be on current directory!" << endl;
		return 1;
	}
	const int memorySize = atoi(argv[1]);
	char prints;
	const int K = atoi(argv[2]);
	if (2 * K > memorySize)
	{
		cout << "Value of K should be less than or equal to memory size" << endl;
		return 1;
	}
	const int max = atoi(argv[4]);
	const int q = atoi(argv[3]);
	if (max >= 2000001)
	{
		cout << "Maximum value should be up to 2000000." << endl;
		return 2;
	}
	int k[2], in = 0;
	ifstream f[2], *selector = f;

	while(1)
	{
		cout << "Do you want memory print analysis? (y/n)" << endl;
		cout << "Choose: ";
		cin >> prints;
		if (prints == 'y')
			break;
		if (prints == 'n')
			break;
	}

	f[0].open(FILE1); //anoigma arxeiou FILE1 gcc.trace
	if (f[0].is_open() == false) //elegxos arxeiwn
	{
		cout << "Can't open input file: " << FILE1 << endl;
		cout << "Files bzip.trace and gcc.trace must be on current directory!" << endl;
		return 2;
	}
	f[1].open(FILE2); //anoigma arxeiou FILE2 bzip.trace
	if (f[1].is_open() == false) //elegxos arxeiwn
	{
		cout << "Can't open input file: " << FILE2 << endl;
		cout << "Files bzip.trace and gcc.trace must be on current directory!" << endl;
		return 2;
	}

	int timer=0, position;
	Statistics s;
	initStatistics(s);
	Memory mem(memorySize);	
	s.k = K;
	k[0] = k[1] = 0;

	cout << "Simulation started." << endl;
	for (timer = 0; timer < max; increase(&timer))
	{
		//anagnosi enos ixnous apo to antistoixo arxeio
		string line;
		if (selector->eof() == false)
			getline(*selector, line);
				
		if (line.length() >= 10)
		{
			string type, trace;
			trace = line.substr(0, 5);
			type = line.substr(9, 1);
			mem.search(position, trace); //anazitisi tou ixnous sti mnimi
			if (position >= 0)
				increase(&s.hits); //hit
			else
			{
				increase(&s.pagefaults); //page fault
				increase(&k[in]);
				if (k[in] == K + 1)
				{
					k[in] = INIT_K;
					mem.clearPositions(in, &s);					
				}
				mem.putOnMem(in, trace, position, &s);
			}

			if (type != READ) //an to trace einai gia eggrafi
				mem.makeDirty(position); //kanoume ti thesi dirty

			if (shouldPrint(prints))
			{
				cout << "Time: " << timer;
				cout << endl;
				mem.print(false);
			}
		}

		if (timer && !(timer % q)) //ftasame tis q anagnoseis
		{
			increase(&in); in %= 2;
			if (in < 2)
				selector = &f[in];
		}
	}

	if (max < 2000000)
		cout << "Input files read until max value and not completely!" << endl;
	else
		cout << "Input files read completely." << endl;

	cout << "Simulation ended." << endl;
	mem.print(true);
	const double statistic1 = (double)100 * s.hits/((double)s.pagefaults + (double)s.hits);
	const double statistic2 = (double)100 * s.pagefaults/((double)s.pagefaults + (double)s.hits);
	cout << "Memory size: " << memorySize << endl;
	cout << "K: " << K << endl;
	cout << "Reads from disk: " << s.reads << endl;
	if (statistic1 >= 0 && statistic2 >= 0) {
		cout << "Memory hits: " << s.hits << " (" << statistic1 << "%)" << endl;
		cout << "Memory page faults: " << s.pagefaults << " (" << statistic2 << "%)" << endl;
	}
	cout << "Traces read: " << max << endl;

	for (int i = 1; i >= 0; i--)
		f[i].close(); //kleisimo arxeiwn

	return 0;
}

bool shouldPrint(const char p) {
	return p == 'y';
}
