// Stress harness: links with a solution's reconstruct(); for many graphs G builds A(G),
// checks the solution's answer is valid and that the validator's enumeration contains G.
#include "../validator/graphcore.h"
vvi reconstruct(int n, vvi A);
static vvi matOf(const vvi &g) {
	int n = g.size(); vector<ll> d(n, 0); ll m = 0;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g[i][j]) d[i]++, d[j]++, m++;
	vvi A(n, vector<int>(n, -1));
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) A[i][j] = m - d[i] - d[j] + g[i][j];
	return A;
}
static long long cnt = 0, bad = 0, badEnum = 0;
static void one(const vvi &g) {
	int n = g.size(); vvi A = matOf(g); cnt++;
	vvi r = reconstruct(n, A);
	bool ok = (int)r.size() == n;
	for (int i = 0; ok && i < n; i++) { if ((int)r[i].size() != n || r[i][i]) ok = false; for (int j = 0; ok && j < n; j++) if (r[i][j] != r[j][i] || (r[i][j] != 0 && r[i][j] != 1)) ok = false; }
	if (ok) ok = validGraph(n, A, r);
	if (!ok && bad++ < 5) { printf("BAD n=%d\n", n); }
	auto all = allValid(n, A);
	if (find(all.begin(), all.end(), g) == all.end() && badEnum++ < 5) printf("ENUM MISSES G n=%d\n", n);
}
int main(int argc, char **argv) {
	// usage: stress <seed> [exhaustive_max_n=7] [random_max_n=66] [iterations=300000]
	mt19937 rng(atoi(argv[1]));
	int exN = argc > 2 ? atoi(argv[2]) : 7;
	for (int n = 4; n <= exN; n++) {
		int E = n * (n - 1) / 2;
		for (long long mask = 0; mask < (1LL << E); mask++) {
			vvi g(n, vector<int>(n, 0)); int b = 0;
			for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) g[i][j] = g[j][i] = 1;
			one(g);
		}
		printf("exhaustive n=%d done, total=%lld bad=%lld badEnum=%lld\n", n, cnt, bad, badEnum); fflush(stdout);
	}
	int maxN = argc > 3 ? atoi(argv[3]) : 66, iters = argc > 4 ? atoi(argv[4]) : 300000;
	for (int it = 0; it < iters; it++) {
		int n = 7 + rng() % (it % 10 == 0 ? maxN - 6 : min(12, maxN - 6));
		vvi g(n, vector<int>(n, 0));
		int typ = rng() % 6; double p = (rng() % 1001) / 1000.0, q = (rng() % 1001) / 1000.0;
		int f0 = rng() % 4; // 0: iso, 1: full, 2: random, 3: single
		for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) {
			int e = typ == 0 ? 1 : typ == 1 ? 0 : (rng() % 1000 < p * 1000);
			if (typ == 3 && rng() % 50 == 0) e ^= 1;
			g[i][j] = g[j][i] = e;
		}
		if (typ == 4) { for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) g[i][j] = g[j][i] = 1; int a = 1 + rng() % (n - 1), b = 1 + rng() % (n - 1); if (a != b) g[a][b] = g[b][a] = 0; }
		if (typ == 5) { for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) g[i][j] = g[j][i] = 0; int a = 1 + rng() % (n - 1), b = 1 + rng() % (n - 1); if (a != b) g[a][b] = g[b][a] = 1; }
		int one1 = 1 + rng() % (n - 1);
		for (int i = 1; i < n; i++) { int v = f0 == 0 ? 0 : f0 == 1 ? 1 : f0 == 2 ? (rng() % 1000 < q * 1000) : (i == one1); g[0][i] = g[i][0] = v; }
		one(g);
	}
	printf("total=%lld bad=%lld badEnum=%lld\n", cnt, bad, badEnum);
}
