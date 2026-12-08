// subtasks 1-2: brute force over the neighbours of vertex 0, the rest follows from row sums.
#include "graph.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef vector<vector<int>> vvi;
static bool ok(int n, const vvi &A, const vvi &g) {
	vector<ll> d(n); ll m = 0;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g[i][j]) d[i]++, d[j]++, m++;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) if (A[i][j] != m - d[i] - d[j] + g[i][j]) return 0;
	return 1;
}
vvi reconstruct(int n, vvi A) {
	vvi g(n, vector<int>(n, 0));
	if (n == 4) {
		for (int mask = 0; mask < 64; mask++) { int b = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) g[i][j] = g[j][i] = mask >> b & 1; if (ok(n, A, g)) return g; }
		return g;
	}
	int P = n - 4;
	vector<ll> R(n);
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j];
	vector<ll> u(n);
	vector<int> F(n, 1); F[0] = 0;  // binary counter over the neighbours of vertex 0, counting down from all-ones
	for (;;) {
		int d0 = 0; bool good = 1;
		for (int i = 1; i < n; i++) d0 += F[i];
		for (int i = 1; i < n && good; i++) { ll v = R[i] - d0 + F[i]; if (v % P) good = 0; else u[i] = v / P; g[0][i] = g[i][0] = F[i]; }
		if (good) {
		ll lo = LLONG_MAX, hi = LLONG_MIN;
		for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) { ll s = A[i][j] - u[i] - u[j]; lo = min(lo, s); hi = max(hi, s); }
		if (hi - lo <= 1) for (ll m : {-lo, 1 - hi}) {
			for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) g[i][j] = g[j][i] = (A[i][j] - u[i] - u[j] + m) ? 1 : 0;
			if (ok(n, A, g)) return g;
		}
		}
		int i = n - 1; while (i >= 1 && F[i] == 0) F[i--] = 1;
		if (i < 1) break;
		F[i] = 0;
	}
	return g;
}
