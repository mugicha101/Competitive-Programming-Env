#include <bits/stdc++.h>
using namespace std;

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
            if (next == parent) {
                parent = -1;
                continue;
            }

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
// descendant SCCs have smaller ids than predecessor SCCs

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