// alternative correct: guess deg(0), recover neighbours of 0 from residues, check count, then the scalar m.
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
	if (n <= 6) {
		static map<vector<int>, int> tab[7];
		auto key = [&](const vvi &B) { vector<int> k; for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) k.push_back(B[i][j]); return k; };
		int E = n * (n - 1) / 2;
		if (tab[n].empty()) for (int mask = (1 << E) - 1; mask >= 0; mask--) {
			vvi h(n, vector<int>(n, -1)), e(n, vector<int>(n, 0)); vector<int> d(n); int m = 0, b = 0;
			for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) e[i][j] = 1, d[i]++, d[j]++, m++;
			for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) h[i][j] = m - d[i] - d[j] + e[i][j];
			tab[n][key(h)] = mask;
		}
		int mask = tab[n].count(key(A)) ? tab[n][key(A)] : 0, b = 0;
		for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) g[i][j] = g[j][i] = mask >> b & 1;
		return g;
	}
	int N = n - 1, P = N - 3;
	vector<ll> R(n), u(n); vector<int> f(n);
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j];
	for (int d0 = 0; d0 <= N; d0++) {
		int cnt = 0; bool good = 1;
		for (int i = 1; i < n && good; i++) {
			ll r = (((d0 - R[i]) % P) + P) % P;
			if (r > 1) good = 0; else f[i] = r, cnt += r, u[i] = (R[i] - d0 + f[i]) / P;
		}
		if (!good || cnt != d0) continue;
		ll lo = LLONG_MAX, hi = LLONG_MIN;
		for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) { ll s = A[i][j] - u[i] - u[j]; lo = min(lo, s); hi = max(hi, s); }
		if (hi - lo > 1) continue;
		for (ll m : {-lo, 1 - hi}) {
			for (int i = 1; i < n; i++) g[0][i] = g[i][0] = f[i];
			for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) g[i][j] = g[j][i] = A[i][j] - u[i] - u[j] + m;
			if (ok(n, A, g)) return g;
		}
	}
	return g;
}
