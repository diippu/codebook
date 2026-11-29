void dfs1(int n,vector<int>&s)
{
    vis[n]=1;
    for(auto i:g[n])
    {
        if(vis[i]==0)
        {
            dfs1(i,s);
        }
    }
    s.pb(n);
}
void dfs2(int &n,int &who,int &sum)
{
    vis[n]=1;
    par[n]=who;
    sum+=arr[n];
    for(auto i:gt[n])
    {
        if(vis[i]==0)
        {
            dfs2(i,who,sum);
        }
    }
}
int dfs3(int n)
{
    if(mx[n]!=-1)return mx[n];
    int val = 0;
    for(auto i:gm[n])val = max(val,dfs3(i));
    mx[n] = v[n] + val;
    return mx[n];
}
void solve()
{
    //kosaraju first dfs
    for(auto i:st)
    {
        if(vis[i]==0)
        {
            cnt++;
            int sum=0;
            dfs2(i,cnt,sum);
            v[cnt] = sum;
            //cout<<cnt<<" "<<v[cnt]<<endl;
        }
    }
    for(int i=1;i<=n;i++)gt[i].clear();
    for(int i=1;i<=n;i++)
    {
        //cout<<v[i]<<endl;
        for(auto j:g[i])
        {
            if(par[j]!=par[i])
            {
                gm[par[i]].pb(par[j]);
            }
        }
    }
}
