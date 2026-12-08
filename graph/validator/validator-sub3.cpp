#include "graphcore.h"
int main(int argc, char **argv) {
	registerValidation(argc, argv);
	auto ts = readTests();
	for (size_t k = 0; k < ts.size(); k++) {
		ensuref(ts[k].n >= 7, "n < 7");
		bool ok = false;
		for (auto &g : allValid(ts[k].n, ts[k].A)) ok |= v0Isolated(g);
		ensuref(ok, "test %d: no valid graph with isolated vertex 0", (int)k + 1);
	}
}
