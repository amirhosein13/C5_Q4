#include "graphcore.h"
int main(int argc, char **argv) {
	registerValidation(argc, argv);
	auto ts = readTests();
	for (size_t t = 0; t < ts.size(); t++)
		ensuref(!allValid(ts[t].n, ts[t].A).empty(), "test %d: no valid graph exists", (int)t + 1);
}
