#include "graph.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
// BEGIN SECRET
#include <string>
// END SECRET

static char ibuf[1 << 16];
static size_t ipos = 0, ilen = 0;
static int gc() {
	if (ipos == ilen) {
		ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
		ipos = 0;
		if (ilen == 0) return -1;
	}
	return ibuf[ipos++];
}
static int read_int() {
	int c = gc();
	while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
	if (c == -1) { fprintf(stderr, "grader: unexpected end of input\n"); exit(1); }
	bool neg = false;
	if (c == '-') { neg = true; c = gc(); }
	if (c < '0' || c > '9') { fprintf(stderr, "grader: invalid input\n"); exit(1); }
	int x = 0;
	while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
	return neg ? -x : x;
}

static std::vector<char> obuf;
static void flush_out() {
	fwrite(obuf.data(), 1, obuf.size(), stdout);
	obuf.clear();
}

int main() {
	// BEGIN SECRET
	const std::string output_secret = "D3764jJdnPpT5ImTirs1ZTu6xjo5WPcU";
	// END SECRET
	int T = read_int();
	std::vector<std::vector<std::vector<int>>> results(T);
	for (int t = 0; t < T; t++) {
		int n = read_int();
		std::vector<std::vector<int>> A(n, std::vector<int>(n));
		for (int i = 0; i < n; i++)
			for (int j = 0; j < n; j++)
				A[i][j] = read_int();
		std::vector<std::vector<int>> G = reconstruct(n, A);
		bool ok = (int)G.size() == n;
		for (int i = 0; ok && i < n; i++) {
			if ((int)G[i].size() != n) ok = false;
			for (int j = 0; ok && j < n; j++)
				if (G[i][j] != 0 && G[i][j] != 1) ok = false;
		}
		if (!ok) {
			// BEGIN SECRET
			printf("%s\n", output_secret.c_str());
			printf("WA\n");
			// END SECRET
			printf("Invalid return value of reconstruct in call %d\n", t + 1);
			fflush(stdout);
			return 0;
		}
		results[t] = G;
	}
	fclose(stdin);
	// BEGIN SECRET
	printf("%s\n", output_secret.c_str());
	printf("OK\n");
	fflush(stdout);
	// END SECRET
	for (int t = 0; t < T; t++) {
		int n = results[t].size();
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				obuf.push_back('0' + results[t][i][j]);
				obuf.push_back(j + 1 == n ? '\n' : ' ');
			}
			if (obuf.size() > (1 << 16)) flush_out();
		}
	}
	flush_out();
	fclose(stdout);
	return 0;
}
