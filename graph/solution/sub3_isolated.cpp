// subtask 3: vertex 0 isolated => row sums give everything directly.
#include "graph.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef vector<vector<int>> vvi;
vvi reconstruct(int n, vvi A) {
	vvi g(n, vector<int>(n, 0));
	int N = n - 1, P = N - 3;
	if (P <= 0) return g;
	vector<ll> R(n); ll S = 0;
	for (int i = 1; i < n; i++) { for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j]; S += R[i]; }
	ll M = S / ((ll)P * (N - 2));
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) g[i][j] = A[i][j] - M + (M - R[i] / P) + (M - R[j] / P);
	return g;
}
