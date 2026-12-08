#include <bits/stdc++.h>
const long double EPS = 1e-10;
const long long int M = (long long int) 1e9 + 7;//998'244'353;
using namespace std;
//insert policy here

//insert mintcode here

//insert randnum here

#if defined (ONLINE_JUDGE) || !__has_include (</home/sidlad/Desktop/Coding Folder/c and cpp codes/Debug.h>)
    void _exe() {}
    template <typename T, typename... V>
    const T& _exe(const T &t,const V&... v) {return t;}
    template <typename T, typename... V>
    T& _exe(T &t,V&... v) {return t;}
    #define debug(x...) (_exe(x))
    
    class CNothing {} cnothing;
    template <typename T>
    const CNothing& operator<<(const CNothing& proxy, const T&) {return proxy;}
    const CNothing& operator<<(const CNothing& proxy, std::ostream& (*)(std::ostream&)) {return proxy;}
    #define cerr cnothing
#else
    #include </home/sidlad/Desktop/Coding Folder/c and cpp codes/Debug.h>
#endif

#define int long long
#define double long double
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
#define endl '\n' //comment out for interactive problems
#define cout(x) cout << ((x) ? "YES" : "NO") << endl
#define rep(it, start, end) for (auto it = start; it != end; ++it)
#define arrput(var) for (auto &inVar : var) {cin >> inVar;}
#define arrprint(var) for (auto outVar : var) {cout << outVar << ' ';} cout << endl

const int INF =
#ifdef int
    LLONG_MAX/2
#else
    INT_MAX/2
#endif
;

template<typename T=int>
T input() {
    T x;
    cin >> x;
    return x;
}

template<typename T> struct SegTree { // cmb(ID,b) = b
    T ID; T (*cmb)(T a, T b);
    int n; vector<T> seg;
    SegTree(){} // for late init
    SegTree(int _n, T id, T _cmb(T, T)) {
        ID = id; cmb = _cmb;
        for (n = 1; n < _n; ) n *= 2; 
        seg.assign(2*n,ID); 
    }
    void pull(int p) { seg[p] = cmb(seg[2*p],seg[2*p+1]); }
    void upd(int p, T val) { // set val at position p
        seg[p += n] = val; for (p /= 2; p; p /= 2) pull(p); }
    T query(int l, int r) {    // zero-indexed, inclusive
        T ra = ID, rb = ID;
        for (l += n, r += n+1; l < r; l /= 2, r /= 2) {
            if (l&1) ra = cmb(ra,seg[l++]);
            if (r&1) rb = cmb(seg[--r],rb);
        }
        return cmb(ra,rb);
    }
};

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

struct HLD {
    int n;
    vi depth, par, siz, rt, pos;
    vector<vi>& adj;
    int tim = 0;
    SegTree<int> st;
    HLD(vector<vi>& adj): adj(adj), n(adj.size()), depth(n), par(n), siz(n), rt(n), pos(n) {
        rt[1] = 1;
        dfs1();
        dfs2();
        st = SegTree<int>(n - 1, 0, [](auto a, auto b){ return a + b;});
    }

    void dfs1(int node=1, int p=0, int d=0) {
        if(p) adj[node].erase(find(all(adj[node]), p)), par[node] = p;
        siz[node] = 1;
        depth[node] = d++;
        for(auto& c: adj[node]) {
            dfs1(c, node, d);
            siz[node] += siz[c];
            if(siz[c] > siz[adj[node][0]]) swap(c, adj[node][0]);
        }
    }

    void dfs2(int node=1) {
        pos[node] = tim ++;
        for(auto c: adj[node]) {
            rt[c] = c == adj[node][0] ? rt[node] : c;
            dfs2(c);
        }
    }

    void modify(int i, int x) {
        st.upd(pos[i], x);
    }

    int query(int a, int b) {
        int res = 0;
        for(; rt[a] != rt[b]; b = par[rt[b]]) {
            if(depth[rt[a]] > depth[rt[b]]) swap(a, b);
            res += st.query(pos[rt[b]], pos[b]);
        }
        assert(rt[a] == rt[b]);
        if(depth[a] > depth[b]) swap(a, b);
        res += st.query(pos[a], pos[b]);
        return res;
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    // SegTree<int> st(n, -INF, [](auto a, auto b){return a + b;});
    int n, q;
    cin >> n >> q;
    vi val(n + 1);
    for(int i=1;i<=n;++i) cin >> val[i];
    vector<vi> edges(n + 1);
    for(int i=0;i<n-1;++i) {
        int u, v;
        cin >> u >> v;
        edges[u].push_back(v), edges[v].push_back(u);
    }

    HLD hld(edges);
    for(int i=1;i<=n;++i) hld.modify(i, val[i]);
    while(q--) {
        int tc, s, x;
        cin >> tc;
        if(tc == 1) {
            cin >> s >> x;
            hld.modify(s, x);
        } else {
            cin >> s;
            cout << hld.query(1, s) << endl;
        }
    }
}