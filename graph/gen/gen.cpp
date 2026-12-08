// gen -T <tests|0=fill budget> -nmin a -nmax b -type t -v0 m [-p permille] [-q permille] [-budget S] [-seed x]
// type: rand complete empty nearcomp nearempty split star bip matching cycle regular
// v0  : iso full rand one allbutone mix (mix = random choice of modes per test)
// -generic 1: force vertex 0 to have a neighbour and a non-neighbour, and 1..n-1 to have an edge and a non-edge
#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<vector<int>> vvi;

string TYPE, V0; int P, Q; bool GENERIC;

static vvi makeInternal(int N, const string &type) { // vertices 0..N-1 (later shifted by 1)
	vvi g(N, vector<int>(N, 0));
	auto add = [&](int a, int b) { if (a != b) g[a][b] = g[b][a] = 1; };
	auto del = [&](int a, int b) { g[a][b] = g[b][a] = 0; };
	if (type == "rand") { for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) if (rnd.next(1000) < P) add(i, j); }
	else if (type == "complete") { for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) add(i, j); }
	else if (type == "empty") {}
	else if (type == "nearcomp") { for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) add(i, j); int k = rnd.next(1, max(1, P)); for (int t = 0; t < k; t++) { int a = rnd.next(N), b = rnd.next(N); if (a != b) del(a, b); else t--; } }
	else if (type == "nearempty") { int k = rnd.next(1, max(1, P)); for (int t = 0; t < k; t++) { int a = rnd.next(N), b = rnd.next(N); if (a != b) add(a, b); else t--; } }
	else if (type == "split") { int k = rnd.next(1, N - 1); for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) add(i, j); for (int i = 0; i < k; i++) for (int j = k; j < N; j++) if (rnd.next(1000) < P) add(i, j); }
	else if (type == "star") { int c = rnd.next(N); for (int i = 0; i < N; i++) add(c, i); }
	else if (type == "bip") { int k = rnd.next(1, N - 1); for (int i = 0; i < k; i++) for (int j = k; j < N; j++) if (rnd.next(1000) < P) add(i, j); }
	else if (type == "matching") { for (int i = 0; i + 1 < N; i += 2) add(i, i + 1); }
	else if (type == "cycle") { for (int i = 0; i < N; i++) add(i, (i + 1) % N); }
	else if (type == "regular") { int d = max(1, P * N / 1000) / 2; for (int i = 0; i < N; i++) for (int s = 1; s <= d; s++) add(i, (i + s) % N); }
	else quitf(_fail, "unknown type %s", type.c_str());
	return g;
}

static void genTest(int n, const string &type, string v0) {
	int N = n - 1;
	vvi in = makeInternal(N, type);
	vector<int> perm(N); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end());
	vvi g(n, vector<int>(n, 0));
	for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) g[perm[i] + 1][perm[j] + 1] = in[i][j];
	if (v0 == "mix") { const char *ms[] = {"iso", "full", "rand", "one", "allbutone"}; v0 = ms[rnd.next(5)]; }
	int sp = rnd.next(1, N);
	for (int i = 1; i < n; i++) {
		int v;
		if (v0 == "iso") v = 0; else if (v0 == "full") v = 1; else if (v0 == "rand") v = rnd.next(1000) < Q;
		else if (v0 == "one") v = (i == sp); else if (v0 == "allbutone") v = (i != sp);
		else quitf(_fail, "unknown v0 %s", v0.c_str());
		g[0][i] = g[i][0] = v;
	}
	if (GENERIC) { // force: vertex 0 has a neighbour and a non-neighbour; 1..n-1 has an edge and a non-edge
		int a = rnd.next(1, N), b = rnd.next(1, N - 1); if (b >= a) b++;
		bool f0 = 0, f1 = 0; for (int i = 1; i < n; i++) (g[0][i] ? f1 : f0) = 1;
		if (!f1) g[0][a] = g[a][0] = 1;
		if (!f0) g[0][b] = g[b][0] = 0;
		bool e0 = 0, e1 = 0; for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) (g[i][j] ? e1 : e0) = 1;
		int c = rnd.next(1, N), e = rnd.next(1, N - 1); if (e >= c) e++;
		if (!e1) g[c][e] = g[e][c] = 1;
		if (!e0) g[c][e] = g[e][c] = 0;
	}
	vector<ll> d(n, 0); ll m = 0;
	for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g[i][j]) d[i]++, d[j]++, m++;
	printf("%d\n", n);
	string line;
	for (int i = 0; i < n; i++) {
		line.clear();
		for (int j = 0; j < n; j++) {
			ll a = (i == j || i == 0 || j == 0) ? -1 : m - d[i] - d[j] + g[i][j];
			if (j) line += ' ';
			line += to_string(a);
		}
		puts(line.c_str());
	}
}

int main(int argc, char **argv) {
	registerGen(argc, argv, 1);
	int T = opt<int>("T"), nmin = opt<int>("nmin"), nmax = opt<int>("nmax");
	TYPE = opt<string>("type"); V0 = opt<string>("v0");
	P = has_opt("p") ? opt<int>("p") : 500; Q = has_opt("q") ? opt<int>("q") : 500;
	ll budget = has_opt("budget") ? opt<ll>("budget") : 1200000;
	GENERIC = has_opt("generic") && opt<int>("generic");
	if (has_opt("seed")) opt<string>("seed");
	vector<int> ns;
	ll used = 0;
	while ((T == 0 || (int)ns.size() < T) && (int)ns.size() < 60000) {
		int n = rnd.next(nmin, nmax);
		if (used + (ll)n * n > budget) { if (used + (ll)nmin * nmin > budget || T > 0) break; continue; }
		ns.push_back(n); used += (ll)n * n;
	}
	printf("%d\n", (int)ns.size());
	const char *types[] = {"rand", "complete", "empty", "nearcomp", "nearempty", "split", "star", "bip", "matching", "cycle", "regular"};
	for (int n : ns) {
		string t = TYPE;
		if (t == "mix") { t = types[rnd.next(11)]; P = rnd.next(0, 1000); }
		genTest(n, t, V0);
	}
}
