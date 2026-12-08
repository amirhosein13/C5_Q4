// brute force: try every graph (2^(n(n-1)/2)). Only feasible for n <= 7.
#include "graph.h"
#include <bits/stdc++.h>
using namespace std;
typedef vector<vector<int>> vvi;
vvi reconstruct(int n, vvi A) {
	int E = n * (n - 1) / 2;
	vector<pair<int,int>> ed;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) ed.push_back({i, j});
	vvi g(n, vector<int>(n));
	for (long long mask = 0; mask < (1LL << E); mask++) {
		vector<long long> d(n, 0); long long m = 0;
		for (int b = 0; b < E; b++) { int v = mask >> b & 1; g[ed[b].first][ed[b].second] = g[ed[b].second][ed[b].first] = v; if (v) d[ed[b].first]++, d[ed[b].second]++, m++; }
		bool ok = 1;
		for (int i = 1; i < n && ok; i++) for (int j = i + 1; j < n && ok; j++) if (A[i][j] != m - d[i] - d[j] + g[i][j]) ok = 0;
		if (ok) return g;
	}
	return g;
}
