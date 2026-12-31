#include <bits/stdc++.h>

using namespace std;

// idea: divide tree into chains (1 len: light, >1 len: heavy) to enable path traversal in nlogn time
// does this by marking edges to child with max subtree size (i.e. heavy child) as heavy and merging connected heavy edges
// note: modifies adj to remove parent edge and move heavy descendant to 0
// queries construct list of segment tree queries to perform of form (node, first, last) (1 segtree per node)
// if values are assigned to edges instead of nodes:
//  - node value maps to edge from itself to its parent
//  - exclude lca from queries
// note: a is the LCA of original a and b by end of query
// note: for point updates, can either query(stqs,a,a) or update segTree[heavyRoot[a]][heavyOff[a]]
// note: can compress to 1 segtree by assigning each chain a range of indices
// note: MLE can happen if invalid tree (e.g. graph disconnected)

struct HLD {
    vector<int> parent;
    vector<int> depth;
    vector<int> heavyRoot;
    vector<int> heavyOff;
    vector<int> heavySize;

    HLD(vector<vector<int>> &adj, int root = 0) : parent(adj.size()), depth(adj.size()), heavyRoot(adj.size()), heavyOff(adj.size()), heavySize(adj.size()) {
        parent[root] = root;
        iota(heavyRoot.begin(), heavyRoot.end(), 0);
        build(adj, root);
        merge(adj, root, true);
    }

    int build(vector<vector<int>> &adj, int curr) {
        int sts = 1;
        int hsts = 0;
        for (int i = 0; i < adj[curr].size(); ++i) {
            int next = adj[curr][i];
            if (next == parent[curr]) {
                swap(adj[curr][i], adj[curr].back());
                adj[curr].pop_back();
                --i;
                continue;
            }

            parent[next] = curr;
            depth[next] = depth[curr] + 1;
            int nsts = build(adj, next);
            sts += nsts;

            if (nsts > hsts) {
                hsts = nsts;
                swap(adj[curr][i], adj[curr][0]);
            }
        }

        return sts;
    }

    void merge(vector<vector<int>> &adj, int curr, bool newHeavy) {
        if (!newHeavy) heavyRoot[curr] = heavyRoot[parent[curr]];
        heavyOff[curr] = heavySize[heavyRoot[curr]]++;
        for (int i = 0; i < adj[curr].size(); ++i) {
            merge(adj, adj[curr][i], i);
        }
    }

    void query(vector<array<int,3>> &stqs, int a, int b, bool excludeLCA) {
        while (heavyRoot[a] != heavyRoot[b]) {
            int ra = heavyRoot[a], rb = heavyRoot[b];
            if (depth[ra] < depth[rb]) {
                swap(a, b);
                swap(ra, rb);
            }
            stqs.push_back({ra, 0, heavyOff[a]});
            a = parent[ra];
        }

        if (heavyOff[a] > heavyOff[b]) swap(a, b);
        if (heavyOff[a] + excludeLCA <= heavyOff[b]) {
            stqs.push_back({heavyRoot[a], heavyOff[a] + excludeLCA, heavyOff[b]});
        }
    }
};

// example of single segtree optimization:
void example() {
    int n, q; cin >> n >> q;
    vector<vector<int>> adj;
    for (int i = 1; i < n; ++i) {
        int a, b; cin >> a >> b; --a; --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    HLD hld(adj);
    SegTree st(n);
    vector<int> hoff(n);
    for (int i = 0; i+1 < n; ++i) {
        hoff[i+1] = hoff[i] + hld.heavySize[i];
    }
    vector<array<int,3>> stqs;
    while (q--) {
        int a, b; cin >> a >> b;
        hld.query(stqs, a, b, false);
        for (auto [i, sa, sb] : stqs) {
            st.query(hoff[i] + sa, hoff[i] + sb);
        }
    }
}