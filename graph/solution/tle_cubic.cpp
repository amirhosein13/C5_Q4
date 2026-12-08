// correct but O(n^3): tries every deg(0) and fully rebuilds + rechecks the graph each time.
#include "graph.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef vector<vector<int>> vvi;
static unordered_map<ll, int> tab[7]; static bool built[7];
static ll sig(int n, const vvi &A) { ll s = 0; for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) s = s * 8 + A[i][j]; return s; }
static vvi small(int n, const vvi &A) {
	if (!built[n]) { built[n] = 1; int E = n * (n - 1) / 2;
		for (int mask = 0; mask < (1 << E); mask++) { int d[7] = {0}, m = 0, b = 0, e[7][7] = {{0}};
			for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) d[i]++, d[j]++, m++, e[i][j] = 1;
			ll s = 0; for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) s = s * 8 + (m - d[i] - d[j] + e[i][j]);
			tab[n].emplace(s, mask); } }
	int mask = tab[n].count(sig(n, A)) ? tab[n][sig(n, A)] : 0;
	vvi g(n, vector<int>(n, 0)); int b = 0;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) g[i][j] = g[j][i] = 1;
	return g;
}
vvi reconstruct(int n, vvi A) {
	if (n <= 6) return small(n, A);
	int N = n - 1, P = N - 3;
	vector<ll> R(n), u(n), d(n); vector<int> f(n);
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j];
	vvi g(n, vector<int>(n, 0)), best = g;
	bool found = 0;
	for (int d0 = 0; d0 <= N; d0++) for (int side = 0; side < 2; side++) {
		for (int i = 1; i < n; i++) { ll r = (((d0 - R[i]) % P) + P) % P; f[i] = r == 1; u[i] = (R[i] - d0 + f[i]) / P; }
		ll lo = LLONG_MAX, hi = LLONG_MIN;
		for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) { ll s = A[i][j] - u[i] - u[j]; lo = min(lo, s); hi = max(hi, s); }
		ll m = side ? 1 - hi : -lo;
		for (int i = 1; i < n; i++) g[0][i] = g[i][0] = f[i];
		for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) { ll v = A[i][j] - u[i] - u[j] + m; g[i][j] = v == 1; }
		fill(d.begin(), d.end(), 0); ll mm = 0, bad = 0;
		for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && g[i][j]) d[i]++, mm++;
		mm /= 2;
		for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j && A[i][j] != mm - d[i] - d[j] + g[i][j]) bad++;
		if (!bad && !found) found = 1, best = g;
	}
	return best;
}
