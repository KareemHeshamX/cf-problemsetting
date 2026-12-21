#include "testlib.h"

using namespace std;

const int MAX_T = 1e5;
const int MAX_N = 1e4;
const int MAX_K = 1e4;

int main(int argc, char* argv[])
{
	registerValidation(argc, argv);

	int T = inf.readInt(1, MAX_T, "T");
	inf.readEoln();


	for (int i = 0; i < T; i++)
	{
		setTestCase(i + 1);
		inf.readInt(1, MAX_N, "N");
		inf.readSpace();
		inf.readInt(1, MAX_K, "K");
		inf.readEoln();
	}

	inf.readEof();
	return 0;
}
