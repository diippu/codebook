struct FlowEdge {
    int v, u;
    int cap, flow = 0;
    FlowEdge(int v, int u, int cap) : v(v), u(u), cap(cap) {}
};
struct Dinic {
    const int flow_inf = 1e8;
    vector<FlowEdge> edges;
    vector<vector<int>> adj;
    int n, m = 0;
    int s, t;
    vector<int> level, ptr;
    queue<int> q;
    Dinic(int n, int s, int t) : n(n), s(s), t(t) {
        adj.resize(n);
        level.resize(n);
        ptr.resize(n);
    }
    void add_edge(int v, int u, int cap) {
        edges.emplace_back(v, u, cap);
        edges.emplace_back(u, v, cap); // cap if undirected, otherwise 0;(e.g., Bipartite MVC/MIS)
        adj[v].push_back(m);
        adj[u].push_back(m + 1);
        m += 2;
    }
    bool bfs() {
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int id : adj[v]) {
                if (edges[id].cap == edges[id].flow)
                    continue;
                if (level[edges[id].u] != -1)
                    continue;
                level[edges[id].u] = level[v] + 1;
                q.push(edges[id].u);
            }
        }
        return level[t] != -1;
    }
    int dfs(int v, int pushed) {
        if (pushed == 0) return 0;
        if (v == t) return pushed;
        for (int& cid = ptr[v]; cid < (int)adj[v].size(); cid++) {
            int id = adj[v][cid];
            int u = edges[id].u;
            if (level[v] + 1 != level[u]) continue;
            int tr = dfs(u, min(pushed, edges[id].cap - edges[id].flow));
            if (tr == 0) continue;
            edges[id].flow += tr; edges[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }
    int flow() {
        int f = 0;
        while (true) {
            fill(level.begin(), level.end(), -1);
            level[s] = 0;
            q.push(s);
            if (!bfs())
                break;
            fill(ptr.begin(), ptr.end(), 0);
            while (int pushed = dfs(s, flow_inf)) {
                f += pushed;
            }
        }
        return f;
}
    vector<int> min_cut() {
        vector<int> vis(n, 0);
        queue<int> q;
        q.push(s);
        vis[s] = 1;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int id : adj[v]) {
                int u = edges[id].u;
                if (!vis[u] && edges[id].cap > edges[id].flow) {
                    vis[u] = 1;
                    q.push(u);
                }
            }
        }
        return vis;  // vis[v] = 1 → S-side of cut
    }};
// --- Bipartite Minimum Vertex Cover & Maximum Independent Set ---
    // Assumes bipartite graph partitioned into Left set L and Right set R:
    //   - Source `s` has directed edges (s -> u, cap = 1) for all u in L
    //   - Sink `t` has directed edges (v -> t, cap = 1) for all v in R
    //   - Original bipartite edges are directed (u -> v, cap = 1 or flow_inf)
    // Returns {MVC_nodes, MIS_nodes} after computing max flow.
    pair<vector<int>, vector<int>> bipartite_mvc_mis(const vector<int>& L, const vector<int>& R) {
        flow();                    // 1. Compute Max Matching (Max Flow)
        vector<int> vis = min_cut(); // 2. Find nodes reachable from s via alternating paths
        vector<int> mvc, mis;
        // For Left partition L:
        //   Unreachable from s (!vis[u]) -> in MVC (its edge s->u was saturated & cut)
        //   Reachable from s    (vis[u])  -> in MIS
        for (int u : L) {
            if (!vis[u]) mvc.push_back(u);
            else         mis.push_back(u);
        }
        // For Right partition R:
        //   Reachable from s    (vis[v])  -> in MVC (its edge v->t was saturated & cut)
        //   Unreachable from s (!vis[v]) -> in MIS
        for (int v : R) {
            if (vis[v])  mvc.push_back(v);
            else         mis.push_back(v);
        }
        // Guarantee: mvc.size() == max_flow, and mvc.size() + mis.size() == L.size() + R.size()
        return {mvc, mis};
    }};
