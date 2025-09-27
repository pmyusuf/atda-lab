#include <iostream>

#include "cardcarno.h"

using namespace std;

int main(int argc, char *argv[])
{
	if (argc == 3) {
		CardCarno card;
		if (card.calculate(argv[1], argv[2])) {
			vector<string> flatExps = card.getFlatExps();
			for (unsigned int i = 0; i < flatExps.size(); i++)
				cout << flatExps[i] << endl;
			return 0;
		} else
			cout << "Wrong options?!" << endl;
	} else
		cout << "using: " << argv[0] << " form args" << endl <<
				"example (NDF): " << argv[0] << " 1 1110*1100*0100**" << endl <<
				"example (NKF): " << argv[0] << " 0 1110*1100*0100**" << endl;
	return 1;
}
