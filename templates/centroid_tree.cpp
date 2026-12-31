#include <bits/stdc++.h>

using namespace std;

// centroid tree used for centroid decomposition

// idea: recursively divide tree at its centroid
// finding centroid: for tree of size n, start at arbitrary root and recurse down child with subtree size > n/2 until no such child exist (there can be 2 centroids, this finds one of them)
// centroid tree has edge between centroid and new centroids in each disjoint component with centroid removed
// centroid tree LCA of any two points lies on unique path between said points in original tree
// all unique paths in original tree can be uniquely associated to their LCA in the centroid tree (i.e. the first centroid that lies on the path)
// centroid tree is balanced so each node has O(logn) ancestors and can be constructed in O(nlogn)

// main types of queries (from https://threadsiiithyderabad.quora.com/Centroid-Decomposition-of-a-Tree):
// - static queries over all paths: process all paths associated to a centroid, do this for every centroid to cover all paths
//   can be done at time of splitting this centroid during construction of the centroid tree
// - dynamic queries over all paths with fixed endpoint: handle online node property updates and queries
//   maintain some aggregate at each centroid that helps answers queries (such as distance from centroid to marked node in its subtree within the cdc)
//   whenever some node is updated, only need to update its ancestors (including self)
//   whenever we want to query some node, only need to check its ancestors (including self)
//   all paths from query node to another node is uniquely associated to one of the ancestor centroids and is accounted for when traversing said ancestor
//   since aggregate includes nodes in descendant centroid subtrees, need to ensure contribution from lower ancestor subtrees are either excluded or never beats the LCA ancestor
//   - exclusion done by removing contribution of next lower ancestor, which includes contribution of all lower ancestors

// example for handling queries of min dist to marked points:
// when marking node, update for each ancestor its min distance to marked node in its centroid decomp subtree (assume marking can only be added for now)
// to find min dist to a marked node for some node, take min over all ancestors: dist to ancestor + min dist from ancestor to a marked subtree node
// since closest marked node's centroid LCA on path between them, dist from it to said centroid + dist from centroid to query point is distance from query point to closest marked node
// if marking can be removed, use multiset of all dists instead of just min dist (total size of multisets still O(nlogn))
// triangle inequality prevents other ancestors from beating LCA ancestor

// example for counting paths of length k:
// whenever centroid is removed, count paths of length k crossing said centroid via 2sum by traversing components:
// - affix paths are paths from centroid to a node
// - maintain MP: l -> # affix paths of length l ending in a prior component or at centroid (MP = {0 -> 1} to start)
// - figure out MC: l -> # affix paths of length l ending in the current component
// - for each affix path length l ending in current component (MC key), add # paths of affix length l ending in current component (MC val) * # paths of affix length k-l ending in a prior component (PC val)
// - add MC to MP

struct CentroidTree {
    vector<int> cparent; // parent in centroid tree (self if root)
    int croot; // root centroid

    CentroidTree(const vector<vector<int>> &adj, int root = 0) : cparent(adj.size(), -1) {
        vector<int> sts(adj.size());
        vector<bool> del(adj.size());
        update(adj, sts, del, root, -1);
        croot = build(adj, sts, del, root, -1, adj.size());
        cparent[croot] = croot;
    }

    void update(const vector<vector<int>> &adj, vector<int> &sts, vector<bool> &del, int curr, int prev) {
        sts[curr] = 1;
        for (int next : adj[curr]) {
            if (next == prev || del[next]) continue;

            cparent[next] = cparent[curr];
            update(adj, sts, del, next, curr);
            sts[curr] += sts[next];
        }
    }

    int build(const vector<vector<int>> &adj, vector<int> &sts, vector<bool> &del, int curr, int prev, int n) {
        for (int next : adj[curr]) {
            if (next == prev || del[next]) continue;

            if (sts[next] * 2 > n) {
                return build(adj, sts, del, next, curr, n);
            }
        }

        // curr is new centroid (static query here)

        del[curr] = true;
        for (int next : adj[curr]) {
            if (del[next]) continue;

            cparent[next] = curr;
            update(adj, sts, del, next, curr);
            build(adj, sts, del, next, curr, sts[next]);
        }
        return curr;
    }
};