#include <bits/stdc++.h>

using namespace std;

// idea: add "lift" edges that skip a portion of the ancestor path to enable path traversal in logn time (similar to HLD)

// lca binary lifting structure with O(n) space, O(lg(n)) queries, O(1) additions
// lift calc based on https://codeforces.com/blog/entry/74847

// lca techniques:
// incrementing values over path and tracking sum/min/max/etc:
//   track accumulated value on both lift and parent edges, change jump and lca skip ternaries to update this value
//   static? combine at end
//   dynamic? store which lift edges go over each node (note: this can be n^2 worst case by having chain + fan tree, use HLD instead or just add root nodes until it passes since shift of 1 invalides a case)
//   node instead of edge? over edges exclude endpoints, track nodes visited separately, node val instead of parent edge val
// lca(a,b) with tree rooted on arbitrary root r: max depth node of lca(a,r), lca(b,r), lca(a,b)
//                                                only unique one is answer, so xor them: https://stackoverflow.com/questions/25371865/find-multiple-lcas-in-unrooted-tree
// lca of all nodes having value: use euler tour + segtree
// can use jump to find node k above in O(lg(n)), which can be used to find kth node on path between a and b

struct LCATree {
    vector<int> parent;
    vector<int> depth;
    vector<int> lift;
    LCATree(vector<vector<int>> &adj, int root = 0) : parent(adj.size()), depth(adj.size()), lift(adj.size()) {
        parent[root] = root;
        lift[root] = root;
        depth[root] = 0;
        build(adj, root);
    }

    inline int getLift(int curr) {
        int j = lift[curr];
        int jj = lift[j];
        return depth[curr] - depth[j] == depth[j] - depth[jj] ? jj : curr;
    }

    inline int jump(int curr, int targetDepth) {
        return depth[lift[curr]] >= targetDepth ? lift[curr] : parent[curr];
    }

    void build(vector<vector<int>> &adj, int curr) {
        int l = getLift(curr);
        for (int next : adj[curr]) {
            if (next == parent[curr]) continue;

            parent[next] = curr;
            lift[next] = l;
            depth[next] = depth[curr] + 1;
            build(adj, next);
        }
    }

    int lca(int a, int b) {
        if (depth[a] > depth[b]) swap(a, b);
        while (depth[b] > depth[a]) {
            b = jump(b, depth[a]);
        }
        while (a != b) {
            bool skip = lift[a] != lift[b];
            a = skip ? lift[a] : parent[a];
            b = skip ? lift[b] : parent[b];
        }
        return a;
    }

    int lca(int a, int b, int root) {
        return lca(a,b) ^ lca(a,root) ^ lca(b,root);
    }

    int dist(int a, int b) {
        return depth[a] + depth[b] - depth[lca(a,b)] * 2;
    }

    int kAbove(int curr, int k) {
        assert(k >= 0 && k <= depth[curr]);
        int td = depth[curr] - k;
        while (depth[curr] > td) curr = jump(curr, td);
        return curr;
    }

    int kthOnPath(int a, int b, int k) {
        int c = lca(a,b);
        int da = depth[a] - depth[c];
        int db = depth[b] - depth[c];
        assert(k >= 0 && k <= da + db);
        return k == da ? c : k < da ? kAbove(a,k) : kAbove(b, da + db - k);
    }

    // dynamic

    LCATree() : parent(1), depth(1), lift(1) {}

    int addChild(int curr) {
        parent.push_back(curr);
        lift.push_back(getLift(curr));
        depth.push_back(depth[curr] + 1);
        return parent.size()-1;
    }
};