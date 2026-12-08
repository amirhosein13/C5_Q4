// Shared by validators: reads tests strictly and enumerates ALL valid graphs of a test.
#pragma once
#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<vector<int>> vvi;

static const int MAXT = 60000, MINN = 4, MAXN = 1000;
static const ll MAXSUM = 1200000;

struct Test { int n; vvi A; };

static inline vector<Test> readTests() {
	vector<Test> ts;
	int T = inf.readInt(1, MAXT, "T"); inf.readEoln();
	ll sum = 0;
	for (int t = 0; t < T; t++) {
		int n = inf.readInt(MINN, MAXN, "n"); inf.readEoln();
		sum += (ll)n * n;
		ensuref(sum <= MAXSUM, "sum of n^2 exceeds %lld", MAXSUM);
		ll mx = (ll)(n - 2) * (n - 3) / 2;
		vvi A(n, vector<int>(n));
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				if (j) inf.readSpace();
				if (i == j || i == 0 || j == 0) A[i][j] = inf.readInt(-1, -1, "A_ij");
				else A[i][j] = inf.readInt(0, (int)mx, "A_ij");
			}
			inf.readEoln();
		}
		for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) ensuref(A[i][j] == A[j][i], "A not symmetric (test %d)", t + 1);
		ts.push_back({n, A});
	}
	inf.readEof();
	return ts;
}

static inline bool validGraph(int n, const vvi &A, const vvi &g) {
	vector<ll> d(n, 0); ll m = 0;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g[i][j]) d[i]++, d[j]++, m++;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) if (A[i][j] != m - d[i] - d[j] + g[i][j]) return false;
	return true;
}

static map<ll, vector<int>> smallTab[7];
static bool smallBuilt[7];
static inline vector<vvi> allValid(int n, const vvi &A) {
	vector<vvi> res;
	if (n <= 6) {
		int E = n * (n - 1) / 2;
		if (!smallBuilt[n]) {
			smallBuilt[n] = true;
			for (int mask = 0; mask < (1 << E); mask++) {
				int d[7] = {0}, m = 0, b = 0, e[7][7] = {{0}};
				for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) d[i]++, d[j]++, m++, e[i][j] = 1;
				ll s = 0;
				for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) s = s * 8 + (m - d[i] - d[j] + e[i][j]);
				smallTab[n][s].push_back(mask);
			}
		}
		ll s = 0;
		for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) s = s * 8 + A[i][j];
		auto it = smallTab[n].find(s);
		if (it == smallTab[n].end()) return res;
		for (int mask : it->second) {
			vvi g(n, vector<int>(n, 0)); int b = 0;
			for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, b++) if (mask >> b & 1) g[i][j] = g[j][i] = 1;
			res.push_back(g);
		}
		return res;
	}
	// n >= 7: every valid graph is among <= 4 candidates (see solution notes)
	int P = n - 4;
	vector<ll> R(n, 0);
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j];
	vector<int> df(n, 0); vector<ll> dd(n, 0);
	for (int i = 1; i < n; i++) {
		ll x = R[i] - R[1], c = ((x % P) + P) % P;
		int t;
		if (c == 0) t = 0; else if (c == 1) t = 1; else if (c == P - 1) t = -1; else return res;
		df[i] = t; dd[i] = -(x - t) / P;
	}
	ll lo = LLONG_MAX, hi = LLONG_MIN;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) { ll s = A[i][j] + dd[i] + dd[j]; lo = min(lo, s); hi = max(hi, s); }
	set<ll> Ks = {lo, hi - 1};
	for (int f1 = 0; f1 <= 1; f1++) for (ll K : Ks) {
		vvi g(n, vector<int>(n, 0)); bool good = true;
		for (int i = 1; i < n && good; i++) { int v = f1 - df[i]; if (v < 0 || v > 1) good = false; else g[0][i] = g[i][0] = v; }
		for (int i = 1; i < n && good; i++) for (int j = i + 1; j < n && good; j++) {
			ll v = A[i][j] + dd[i] + dd[j] - K;
			if (v < 0 || v > 1) good = false; else g[i][j] = g[j][i] = (int)v;
		}
		if (good && validGraph(n, A, g)) res.push_back(g);
	}
	return res;
}

static inline bool v0Isolated(const vvi &g) { for (int x : g[0]) if (x) return false; return true; }
static inline bool genericGraph(const vvi &g) {
	int n = g.size(); bool f0 = false, f1 = false, e0 = false, e1 = false;
	for (int i = 1; i < n; i++) (g[0][i] ? f1 : f0) = true;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) (g[i][j] ? e1 : e0) = true;
	return f0 && f1 && e0 && e1;
}
