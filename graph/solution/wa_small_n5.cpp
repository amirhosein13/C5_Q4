// WRONG: small-case table only up to n=5; n=6 goes to the general method where modulus 2 is ambiguous.
#include "graph.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<vector<int>> vvi;

static bool ok(int n, const vvi &A, const vvi &g) {
	vector<ll> d(n, 0); ll m = 0;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g[i][j]) d[i]++, d[j]++, m++;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++)
		if (A[i][j] != m - d[i] - d[j] + g[i][j]) return false;
	return true;
}

static unordered_map<ll, int> tab[7];
static bool built[7];
static ll sig(int n, const vvi &A) {
	ll s = 0;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) s = s * 8 + A[i][j];
	return s;
}
static vvi fromMask(int n, int mask) {
	vvi g(n, vector<int>(n, 0)); int b = 0;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) g[i][j] = g[j][i] = 1;
	return g;
}
static void build(int n) {
	built[n] = 1; int E = n * (n - 1) / 2;
	for (int mask = 0; mask < (1 << E); mask++) {
		int d[7] = {0}, m = 0, b = 0, e[7][7] = {{0}};
		for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) d[i]++, d[j]++, m++, e[i][j] = 1;
		ll s = 0;
		for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) s = s * 8 + (m - d[i] - d[j] + e[i][j]);
		tab[n].emplace(s, mask);
	}
}

vvi reconstruct(int n, vvi A) {
	if (n <= 5) {
		if (!built[n]) build(n);
		auto it = tab[n].find(sig(n, A));
		return fromMask(n, it == tab[n].end() ? 0 : it->second);
	}
	int P = n - 4;
	vector<ll> R(n, 0);
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j];
	vector<int> df(n, 0); vector<ll> dd(n, 0);
	bool has1 = 0, hasm = 0;
	for (int i = 1; i < n; i++) {
		ll x = R[i] - R[1], c = ((x % P) + P) % P;
		int t = c == 0 ? 0 : c == 1 ? 1 : c == P - 1 ? -1 : 0;
		df[i] = t; dd[i] = -(x - t) / P;
		if (t == 1) has1 = 1;
		if (t == -1) hasm = 1;
	}
	ll lo = LLONG_MAX, hi = LLONG_MIN;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) {
		ll s = A[i][j] + dd[i] + dd[j];
		lo = min(lo, s); hi = max(hi, s);
	}
	vector<int> F; if (!hasm) F.push_back(1); if (!has1) F.push_back(0);
	vvi g(n, vector<int>(n, 0));
	for (int f1 : F) for (ll K : {lo, hi - 1}) {
		bool good = 1;
		for (int i = 1; i < n && good; i++) {
			int v = f1 - df[i];
			if (v < 0 || v > 1) good = 0;
			g[0][i] = g[i][0] = v;
		}
		for (int i = 1; i < n && good; i++) for (int j = i + 1; j < n && good; j++) {
			ll v = A[i][j] + dd[i] + dd[j] - K;
			if (v < 0 || v > 1) good = 0;
			g[i][j] = g[j][i] = v;
		}
		if (good && ok(n, A, g)) return g;
	}
	return g;
}
