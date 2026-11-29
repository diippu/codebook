struct Edge {
    int u, v, w;
};
const int N = 3e6+5;
int tarjan_index = 0;
stack<int> st;
vector<vector<int>> sccs;
vector<int>nodes;
vector<Edge>edges;
vector<Edge>new_edges;
vector<pair<int,int>>g[N];
vector<int>vis(N);
vector<ll>dp(N, -1);
vector<vector<pair<int, int>>> graph(N);
vector<int> indices(N, -1), lowlink(N, -1);
vector<bool> on_stack(N, false);
vector<ll> scc_internal_weights(N, 0);
vector<int> node_to_scc(N, 0);
void strongconnect(int v)
{
    indices[v] = tarjan_index;
    lowlink[v] = tarjan_index;
    tarjan_index++;
    st.push(v);
    on_stack[v] = true;
    for (const auto& edge : graph[v])
    {
        int w = edge.first;
        if (indices[w] == -1)
        {
            strongconnect(w);
            lowlink[v] = min(lowlink[v], lowlink[w]);
        }
        else if (on_stack[w])
        {
            lowlink[v] = min(lowlink[v], indices[w]);
        }
    }
    if (lowlink[v] == indices[v])
    {
        vector<int> scc;
        while (true)
        {
            int w = st.top();
            st.pop();
            on_stack[w] = false;
            scc.push_back(w);
            if (w == v) break;
        }
        sccs.push_back(scc);
    }
}
void compressCycles()
{
    for (const auto& edge : edges)
    {
        graph[edge.u].push_back({edge.v, edge.w});
    }
    for (int node : nodes)
    {
        if (indices[node] == -1)
        {
            strongconnect(node);
        }
    }
    int max_node = 0;
    for (int node : nodes)
    {
        max_node = max(max_node, node);
    }
    int next_super_node_id = max_node + 1;

    for (const auto& scc : sccs)
    {
        if (scc.size() == 1)
        {
            node_to_scc[scc[0]] = scc[0];
        }
        else
        {
            for (int node : scc)
            {
                node_to_scc[node] = next_super_node_id;
            }
            next_super_node_id++;
        }
    }
    for (const auto& edge : edges)
    {
        if (node_to_scc[edge.u] == node_to_scc[edge.v])
        {
            scc_internal_weights[node_to_scc[edge.u]] += calc(edge.w);
            // cout<<edge.u<<" "<<edge.v<<" "<<edge.w<<endl;
        }
    }
    for (const auto& edge : edges)
    {
        int scc_u = node_to_scc[edge.u];
        int scc_v = node_to_scc[edge.v];

        if (scc_u != scc_v)
        {
            // int new_weight = edge.w + scc_internal_weights[scc_v];
            int new_weight = edge.w;
            new_edges.pb({scc_u, scc_v, new_weight});
        }
    }
}
ll dfs(ll n)
{
    if(dp[n]!=-1)return dp[n];
    ll mx = 0;
    for(auto i:g[n])
    {
        mx = max(mx , i.ss + dfs(i.ff));
    }
    return dp[n] = scc_internal_weights[n] + mx;
}
void solve()
{
    int n,m;cin>>n>>m;
    for(int i=1;i<=n;i++)nodes.push_back(i);
    //edge input
    int s;cin>>s; //start pos
    compressCycles();
    for(auto i:new_edges)
    {
        g[i.u].pb({i.v,i.w});
    }
    ll ans=dfs(node_to_scc[s]);
    cout<<ans<<endl;
}
