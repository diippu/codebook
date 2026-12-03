struct node {
    ll sum;
    node() {
        sum = 0;
    }
};
const int N = 2e5 + 5;
const ll inf = (ll) 1e18;
vector<node> seg1(4 * N), seg2(4 * N);
vector<ll> lazy1(4 * N, 0), lazy2(4 * N, 0); 

void push(int ind, int al, int ar, vector<node> &seg, vector<ll> &lazy) {
    seg[ind].sum += 1ll * (ar - al + 1) * lazy[ind];
    if(al != ar) {
        lazy[2 * ind] += lazy[ind];
        lazy[2 * ind + 1] += lazy[ind];
    }
    lazy[ind] = 0;
}

node merge(node a, node b) {
    node cur;
    cur.sum = a.sum + b.sum;
    return cur;
}

void update(int ind, int al, int ar, int l, int r, ll val, vector<node> &seg, vector<ll> &lazy) {
    push(ind, al, ar, seg, lazy);
    if(l <= al && ar <= r) {
        lazy[ind] += val;
        push(ind, al, ar, seg, lazy);
        return;
    }
    if(r < al || l > ar) return;
    int mid = (al + ar) / 2;
    update(2 * ind, al, mid, l, r, val, seg, lazy);
    update(2 * ind + 1, mid + 1, ar, l, r, val, seg, lazy);
    seg[ind] = merge(seg[2 * ind], seg[2 * ind + 1]);
}

node query(int ind, int al, int ar, int l, int r, vector<node> &seg, vector<ll> &lazy) {
    push(ind, al, ar, seg, lazy);
    if(l <= al && ar <= r) return seg[ind];
    if(l > ar || r < al) {
        node cur; 
        return cur;
    }
    int mid = (al + ar) / 2;
    node left = query(2 * ind, al, mid, l, r, seg, lazy);
    node rt = query(2 * ind + 1, mid + 1, ar, l, r, seg, lazy);
    return merge(left, rt);
}
