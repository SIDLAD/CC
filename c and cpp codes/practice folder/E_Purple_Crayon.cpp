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

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

int n, k, u, v;
vi edges[(int)2e5 + 1];
bool rcolored[(int)2e5 + 1];
int redColoredCnt = 0, blueColoredCnt = 0;

template <typename T = pii, typename V = int>
struct segtree
{
    int n;
    vector<T> tree;
    vector<V> lazy;
    T zero = {-INF, -1}; // Change according to QUERY operation
    V lazy_zero = 0; // Change according to MODIFY operation

    segtree(int sz)
    {
        n = sz;
        tree.clear();
        lazy.clear();
        tree.resize(2 * sz - 1, zero);
        lazy.resize(2 * sz - 1, lazy_zero);
    }

    template <typename U>
    segtree(vector<U> &v) : segtree(v.size())
    {
        build(v);
    }

    T combine(T a, T b)
    {
        // Change according to QUERY operation
        return max(a,b);
    }

    template <typename U>
    void build(vector<U> &v, int id = 0, int segl = 0, int segr = -1)
    {
        if (segr == -1)segr = n - 1;
        if (segl == segr)
        {
            tree[id] = v[segl];  // Change according to MODIFY operation
            return;
        }
        int mid = (segl + segr) / 2;
        build(v, id + 1, segl, mid);
        build(v, id + 2 * (mid - segl + 1), mid + 1, segr);
        tree[id] = combine(tree[id + 1], tree[id + 2 * (mid - segl + 1)]);
    }

    void propagate(int id, int segl, int segr)
    {
        if(lazy[id] == lazy_zero)return;
        if(segl != segr)
        {
            int mid = (segl + segr) / 2;
            array<int , 2> children= {id + 1, id + 2 * (mid - segl + 1)};
            for(auto child : children)
            {
                tree[child].first += lazy[id];  // Change according to MODIFY operation
                lazy[child] += lazy[id];  // Change according to MODIFY operation
            }
        }
        lazy[id] = lazy_zero;
    }

    template <typename U>
    void modify(U val, int index_l, int index_r, int id = 0, int segl = 0, int segr = -1)
    {
        if (segr == -1)segr = n - 1;
        if (index_l > index_r || index_l > segr || segl > index_r)
        {
            return;
        }
        propagate(id, segl, segr);
        
        if (segl >= index_l && segr <= index_r)
        {
            tree[id].first += val; // Change according to MODIFY operation
            lazy[id] += val; // Change according to MODIFY operation
            return;
        }
        int mid = (segl + segr) / 2;
        modify(val, index_l, index_r, id + 1, segl, mid);
        modify(val, index_l, index_r, id + 2 * (mid - segl + 1), mid + 1, segr);
        tree[id] = combine(tree[id + 1], tree[id + 2 * (mid - segl + 1)]);
    }
    template <typename U>
    auto modify(U val, int index) { return modify(val, index, index); }

    T query(int index_l, int index_r, int id = 0, int segl = 0, int segr = -1)
    {
        if (segr == -1)segr = n - 1;
        if (index_l > index_r || index_l > segr || segl > index_r)
        {
            return zero;
        }
        propagate(id, segl, segr);
        
        if (segl >= index_l && segr <= index_r)
        {
            return tree[id];
        }
        int mid = (segl + segr) / 2;
        T leftVal = query(index_l, index_r, id + 1, segl, mid);
        T rightVal = query(index_l, index_r, id + 2 * (mid - segl + 1), mid + 1, segr);
        return combine(leftVal, rightVal);
    }
    auto query(int index) { return query(index, index); }
};

int in[(int)2e5 + 1];
int out[(int)2e5 + 1];
int depth[(int)2e5 + 1];
int parent[(int)2e5 + 1];
int timer = 0;
vector<pii> euler;

void dfs(int x=1, int p=-1, int d=1) {
    parent[x] = p;
    depth[x] = d;
    in[x] = timer++;
    euler.emplace_back(d, x);
    for(auto nbr: edges[x]) if(nbr != p)
        dfs(nbr, x, d + 1);
    out[x] = timer - 1;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    int mxAns = -INF;
    cin >> n >> k;
    rep(_,0,n-1) {
        cin >> u >> v;
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    int lfCnt = 0;
    for(int i=2;i<=n;++i) if(sz(edges[i]) == 1) {
        lfCnt += 1;
    }
    if(lfCnt <= k) {
        int hf = min(max(lfCnt, n / 2), k);
        mxAns = max(mxAns, hf * (n - hf));
    }

    dfs();
    segtree st(euler);
    blueColoredCnt = n;

    rep(_, 0, min(k, lfCnt)) {
        auto [__, node] = st.query(0, n - 1);
        debug(__, node);
        assert(edges[node].size() == 1);
        int top = -1;
        int nodec = node;
        while(nodec >= 1 and rcolored[nodec] == false) {
            top = depth[nodec];
            nodec = parent[nodec];
        }
        assert(top != -1);
        nodec = node;
        while(nodec >= 1 and rcolored[nodec] == false) {
            rcolored[nodec] = true;
            blueColoredCnt --;
            st.modify(-2e5 - 1, in[nodec]);
            for(auto nbr: edges[nodec]) if(parent[nodec] != nbr and rcolored[nbr] == false) {
                int delta = depth[nbr] - top;
                debug(nbr, depth[nbr], top);
                assert(delta > 0);
                st.modify(-delta, in[nbr], out[nbr]);
            }
            nodec = parent[nodec];
        }
        redColoredCnt += 1;

        int curAns = redColoredCnt * (n - redColoredCnt);
        int useBlue = min(blueColoredCnt, n / 2);
        curAns -= useBlue * (n - useBlue);
        mxAns = max(curAns, mxAns);
    }

    cout << mxAns << endl;
}