// subtask 3 idea but sums kept in int: overflows on large dense graphs.
#include "graph.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef vector<vector<int>> vvi;
vvi reconstruct(int n, vvi A) {
	vvi g(n, vector<int>(n, 0));
	int N = n - 1, P = N - 3;
	if (P <= 0) return g;
	vector<int> R(n); int S = 0;
	for (int i = 1; i < n; i++) { for (int j = 1; j < n; j++) if (i != j) R[i] += A[i][j]; S += R[i]; }
	int M = S / (P * (N - 2));
	for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) if (i != j) g[i][j] = A[i][j] - M + (M - R[i] / P) + (M - R[j] / P);
	return g;
}
