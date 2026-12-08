// subtask 4: decode degree differences and vertex-0 edges from row sums mod (n-4); no special cases.
#include "graph.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef vector<vector<int>> vvi;
vvi reconstruct(int n, vvi A) {
	vvi g(n, vector<int>(n, 0));
	if (n <= 6) return g;
	int P = n - 4;
	vector<ll> R(n), dd(n); vector<int> df(n); int f1 = 1;
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j];
	for (int i = 1; i < n; i++) {
		ll x = R[i] - R[1], c = ((x % P) + P) % P;
		int t = c == 0 ? 0 : c == 1 ? 1 : -1;
		df[i] = t; dd[i] = -(x - t) / P;
		if (t == -1) f1 = 0;
	}
	ll lo = LLONG_MAX;
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) lo = min(lo, A[i][j] + dd[i] + dd[j]);
	for (int i = 1; i < n; i++) g[0][i] = g[i][0] = f1 - df[i];
	for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) g[i][j] = g[j][i] = A[i][j] + dd[i] + dd[j] - lo;
	return g;
}
