// CMS-protocol checker: checker <input> <correct_output> <contestant_output>
// prints score (0/1) to stdout, message to stderr. Does not use the correct output.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const string output_secret = "D3764jJdnPpT5ImTirs1ZTu6xjo5WPcU";

struct Reader {
	FILE *f; bool eof = false;
	explicit Reader(const char *p) { f = fopen(p, "rb"); }
	bool ok() const { return f != nullptr; }
	// reads next whitespace-separated token (max 64 chars); returns false on EOF
	bool token(string &s) {
		s.clear(); int c = getc(f);
		while (c != EOF && isspace(c)) c = getc(f);
		if (c == EOF) return false;
		while (c != EOF && !isspace(c)) { if (s.size() < 64) s += (char)c; c = getc(f); }
		return true;
	}
};

[[noreturn]] static void verdict(double sc, const string &v, const string &msg) {
	printf("%g\n", sc);
	fprintf(stderr, "%s\n%s\n", v.c_str(), msg.c_str());
	exit(0);
}
[[noreturn]] static void wa(const string &msg) { verdict(0, "Output isn't correct", msg); }
[[noreturn]] static void fail(const string &msg) { fprintf(stderr, "Judge failure: %s\n", msg.c_str()); exit(1); }

static int readInputInt(FILE *f) { int x; if (fscanf(f, "%d", &x) != 1) fail("bad input file"); return x; }

int main(int argc, char **argv) {
	if (argc < 4) fail("usage: checker input correct_output contestant_output");
	FILE *in = fopen(argv[1], "rb");
	if (!in) fail("cannot open input");
	Reader out(argv[3]);
	if (!out.ok()) wa("cannot open contestant output");
	string tok;
	if (!out.token(tok) || tok != output_secret) wa("Possible tampering with the output");
	if (!out.token(tok)) wa("Unexpected end of output");
	if (tok != "OK") {
		if (tok == "WA") wa("Invalid return value of reconstruct (wrong size or values other than 0/1)");
		wa("Possible tampering with the output");
	}
	int T = readInputInt(in);
	for (int t = 1; t <= T; t++) {
		int n = readInputInt(in);
		vector<vector<int>> A(n, vector<int>(n));
		for (auto &r : A) for (auto &x : r) x = readInputInt(in);
		vector<vector<char>> g(n, vector<char>(n));
		for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
			if (!out.token(tok)) wa("Unexpected end of output in call " + to_string(t));
			if (tok != "0" && tok != "1") wa("Call " + to_string(t) + ": invalid token '" + tok + "'");
			g[i][j] = tok[0] - '0';
		}
		for (int i = 0; i < n; i++) {
			if (g[i][i]) wa("Call " + to_string(t) + ": diagonal entry [" + to_string(i) + "][" + to_string(i) + "] is not 0");
			for (int j = i + 1; j < n; j++) if (g[i][j] != g[j][i])
				wa("Call " + to_string(t) + ": matrix is not symmetric at [" + to_string(i) + "][" + to_string(j) + "]");
		}
		vector<ll> d(n, 0); ll m = 0;
		for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g[i][j]) d[i]++, d[j]++, m++;
		for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) {
			ll rem = m - d[i] - d[j] + g[i][j];
			if (rem != A[i][j])
				wa("Call " + to_string(t) + ": removing vertices " + to_string(i) + " and " + to_string(j) + " leaves " +
				   to_string(rem) + " edges, expected " + to_string(A[i][j]));
		}
	}
	if (out.token(tok)) wa("Extra data at the end of output");
	verdict(1, "Output is correct", "");
}
