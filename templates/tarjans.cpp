#include <bits/stdc++.h>
using namespace std;

    // R=1, B=0
    // each participant needs at least 2 guesses satisfied, denoted as A, B, C
    // if !A, then we know B and C
    // thus !A -> B, !A -> C
    // if !A -> A and A -> !A then not satsifiable, otherwise is satisfiable
    // solved with SCC

    // to figure out assignment: guess A=1, if causes rest to become unsatisfiable then A=0

    auto id = [](int x, bool val) {
        return x * 2 + val;
    };
    auto neg = [](int x) {
        return x ^ 1;
    };
    vector<vector<bool>> adj(k*2, vector<bool>(k*2));
    for (int i = 0; i < n; ++i) {
        int a, b, c;
        char av, bv, cv;
        cin >> a >> av >> b >> bv >> c >> cv;

        int ai = id(a, av == 'R'), bi = id(b, bv == 'R'), ci = id(c, cv == 'R');
        adj[neg(ai)][bi] = true;
        adj[neg(ai)][ci] = true;
        adj[neg(bi)][ai] = true;
        adj[neg(bi)][ci] = true;
        adj[neg(ci)][ai] = true;
        adj[neg(ci)][bi] = true;
    }

    for (int k = 0; k < k*2; ++k) {
        for (int i = 0; i < k*2; ++i) {
            if (!adj[i][k]) continue;
            for (int j = 0; j < k*2; ++j) {
                if (adj[k][j]) adj[i][j] = true;
            }
        }
    }
    bool sat = true;
    for (int i = 0; sat && i < k*2; ++i) {
        sat = !adj[i][neg(i)];
    }


// finds biconnected components (BCCs), articulation points, and bridges on undirected graphs
// BCC: any maximally sized connected subgraph where can go from any node to any other node in 2 non-overlapping paths (excluding endpoints)
// articulation point: any node where its removal disconnects the graph
// bridge: any edge where its removal disconnects the graph
// any node in multiple BCCs are articulation points

struct BCC {
    int n;
    vector<int> disc;
    vector<int> low;
    vector<bool> artic;
    vector<array<int,2>> bridges;
    vector<vector<int>> bccs;

    int dfs(const vector<vector<int>> &adj, int &time, vector<int> &sub, int curr, int parent) {
        low[curr] = disc[curr] = ++time;
        int desc = 0;
        for (int next : adj[curr]) {
            if (next == parent) continue;

            if (disc[next]) {
                low[curr] = min(low[curr], disc[next]);
            } else {
                ++desc;
                int f = sub.size();
                sub.push_back(next);
                dfs(adj, time, sub, next, curr);
                low[curr] = min(low[curr], low[next]);
                if (disc[curr] <= low[next]) {
                    artic[curr] = true;
                    if (disc[curr] < low[next]) bridges.push_back({curr, next});
                    bccs.emplace_back(sub.begin() + f, sub.end());
                    bccs.back().push_back(curr);
                    sub.resize(f);
                }
            }
        }
        return desc;
    }

    BCC(const vector<vector<int>> &adj) : n(adj.size()), disc(n), low(n), artic(n) {
        int time = 0;
        vector<int> sub;
        for (int i = 0; i < n; ++i) {
            if (disc[i]) continue;
            
            artic[i] = dfs(adj, time, sub, i, -1) > 1;
        }
    }
};

// finds strongly connected components (SCCs) on directed graphs

struct SCC {
    int n;
    vector<int> disc;
    vector<int> low;
    vector<int> scc;
    int numSCCs = 0;
    void dfs(const vector<vector<int>> &adj, int &time, vector<int> &sub, int curr) {
        low[curr] = disc[curr] = ++time;
        for (int next : adj[curr]) {
            if (scc[next] != -1) continue;
            if (disc[next]) {
                low[curr] = min(low[curr], disc[next]);
            } else {
                sub.push_back(next);
                dfs(adj, time, sub, next);
                low[curr] = min(low[curr], low[next]);
            }
        }
        if (low[curr] != disc[curr]) return;

        while (sub.back() != curr) {
            scc[sub.back()] = numSCCs;
            sub.pop_back();
        }
        sub.pop_back();
        scc[curr] = numSCCs++;
    }

    SCC(const vector<vector<int>> &adj) : n(adj.size()), disc(n), low(n), scc(n, -1) {
        int time = 0;
        int numSCCs = 0;
        vector<int> sub;
        for (int i = 0; i < n; ++i) {
            if (disc[i]) continue;
            
            sub.push_back(i);
            dfs(adj, time, sub, i);
        }
    }
};