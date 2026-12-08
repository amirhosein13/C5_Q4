---
title: "Graph Reconstruction"
lang: en
dir: ltr
---

<div class="limits">Time limit: 1 second &nbsp;&nbsp;|&nbsp;&nbsp; Memory limit: 256 MB</div>

VegiCat has an $n \times n$ integer matrix $A$ whose rows and columns are numbered from $0$ to $n-1$. For each $0 \le i, j \le n-1$:

* If $i = j$, $i = 0$, or $j = 0$, then $A[i][j] = -1$.
* Otherwise, $A[i][j]$ is a nonnegative integer.

Help VegiCat construct an undirected simple graph $G$ with $n$ vertices, numbered from $0$ to $n-1$.

For every pair of distinct vertices $i, j$ with $i \ge 1$ and $j \ge 1$, the graph must satisfy the following condition: after deleting vertices $i$ and $j$, together with all edges that have an endpoint at either vertex, exactly $A[i][j]$ edges must remain.

Each pair $(i, j)$ is considered separately; that is, for each pair, start with $G$ before any vertices or edges have been deleted.

It is guaranteed that at least one such graph exists. If there are multiple solutions, you may return any of them.

Note that no information is given about pairs involving vertex $0$.

## Implementation details

You should implement the following procedure:

```cpp
std::vector<std::vector<int>> reconstruct(int n, std::vector<std::vector<int>> A);
```

* $n$: the number of vertices.
* $A$: an array of length $n$, each element of which is an array of length $n$, describing the matrix above.
* The procedure should return the adjacency matrix of the constructed graph: an array of length $n$, each element of which is an array of length $n$. Entry $[i][j]$ must be $1$ if there is an edge between $i$ and $j$, and $0$ otherwise.
* The returned matrix must be symmetric and all of its diagonal entries must be $0$.
* In each run, the procedure may be called several ($T$) times. Each call must be answered independently.

## Constraints

* $1 \le T \le 60\,000$
* $4 \le n \le 1000$
* $0 \le A[i][j] \le \frac{(n-2)(n-3)}{2}$ for each $1 \le i, j \le n-1$ with $i \ne j$
* $A[i][j] = -1$ if $i = j$, $i = 0$ or $j = 0$
* $A[i][j] = A[j][i]$
* The sum of $n^2$ over all calls does not exceed $1\,200\,000$.
* For each call, at least one valid graph exists.

## Subtasks

| Subtask | Score | Additional constraints |
|:---:|:---:|:---|
| 1 | 8 | $n \le 6$ and $T \le 20$ |
| 2 | 12 | $n \le 15$ and $T \le 20$ |
| 3 | 15 | $n \ge 7$, and there is a valid graph in which vertex $0$ is not adjacent to any vertex. |
| 4 | 25 | $n \ge 7$, and there is a valid graph in which vertex $0$ is adjacent to at least one vertex and non-adjacent to at least one vertex, and among vertices $1, \ldots, n-1$ there is at least one edge and at least one non-adjacent pair. |
| 5 | 40 | No additional constraints. |

## Example

Suppose $T = 2$.

In the first call $n = 5$:

```
reconstruct(5, [[-1, -1, -1, -1, -1],
                [-1, -1,  3,  1,  2],
                [-1,  3, -1,  2,  2],
                [-1,  1,  2, -1,  1],
                [-1,  2,  2,  1, -1]])
```

One possible answer is the graph with edges $\{0,1\}$, $\{0,3\}$, $\{0,4\}$, $\{2,3\}$ and $\{3,4\}$. For example, after deleting vertices $1$ and $2$, the edges $\{0,3\}$, $\{0,4\}$ and $\{3,4\}$ remain, and $3 = A[1][2]$. So the procedure may return:

```
[[0, 1, 0, 1, 1],
 [1, 0, 0, 0, 0],
 [0, 0, 0, 1, 0],
 [1, 0, 1, 0, 1],
 [1, 0, 0, 1, 0]]
```

The second call ($n = 7$) is given in the sample input file.

## Sample grader

The sample grader reads the input in the following format:

* line 1: $T$
* then, for each call: a line containing $n$, followed by $n$ lines; line $i$ contains $A[i][0], A[i][1], \ldots, A[i][n-1]$.

For each call, in order, the sample grader prints the returned matrix in $n$ lines ($n$ space-separated integers per line).

If the returned value has wrong dimensions or contains a value other than $0$ and $1$, the sample grader prints an error message. Note that the sample grader does **not** check whether the graph is valid.

### Sample input 1

```
2
5
-1 -1 -1 -1 -1
-1 -1 3 1 2
-1 3 -1 2 2
-1 1 2 -1 1
-1 2 2 1 -1
7
-1 -1 -1 -1 -1 -1 -1
-1 -1 4 5 3 6 5
-1 4 -1 5 4 5 5
-1 5 5 -1 5 7 5
-1 3 4 5 -1 4 4
-1 6 5 7 4 -1 5
-1 5 5 5 4 5 -1
```

### Sample output 1

```
0 1 0 1 1
1 0 0 0 0
0 0 0 1 0
1 0 1 0 1
1 0 0 1 0
0 1 1 0 1 0 0
1 0 0 0 0 1 1
1 0 0 0 1 0 1
0 0 0 0 1 1 0
1 0 1 1 0 0 1
0 1 0 1 0 0 0
0 1 1 0 1 0 0
```
