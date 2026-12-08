#include "graphcore.h"
int main(int argc, char **argv) {
	registerValidation(argc, argv);
	auto ts = readTests();
	ensuref(ts.size() <= 20, "T > 20");
	for (auto &t : ts) ensuref(t.n <= 15, "n > 15");
}
