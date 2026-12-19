// diff array in cycle detection
// add cycle when backedge occurs
void dfs(vector<vector<int>> &adj, vector<int> &diff, vector<bool> &inCycle, vector<int> &parent, vector<bool> &anc, int curr) {
    anc[curr] = true;
    int p = parent[curr];
    for (int next : adj[curr]) {
        if (p == next) continue;

        if (parent[next] == -1) {
            parent[next] = curr;
            dfs(adj, diff, inCycle, parent, anc, next);
            diff[curr] += diff[next];
        } else if (anc[next]) {
            ++diff[curr];
            if (next) --diff[parent[next]];
        }
    }
    anc[curr] = false;
    inCycle[curr] = diff[curr] > 0;
}