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

struct Sum{
    int l, r, t, m;
    Sum(int x):
        m(max(0ll, x)), l(max(0ll, x)), r(max(0ll, x)), t(x) {}
    Sum operator+ (const Sum& o) const {
        Sum s(0);
        s.l = max(l, t + o.l);
        s.r = max(o.r, o.t + r);
        s.t = t + o.t;
        s.m = max({m, o.m, r + o.l});
        return s;
    }
};

struct segtree { // non-lazy
    int n;
    vector<Sum> tree;
    segtree(const vector<int>& a)  {
        n = sz(a);
        tree.resize(2 * n - 1, 0);
        build(a);
    }

    void build(const vector<int>& a, int id = 0, int ss = 0, int se = -1) {
        if(se == -1) se += n;
        if(ss == se) {
            tree[id] = a[ss];
            return;
        }
        int mid = ss + se >> 1;
        int c1 = id + 1, c2 = id + 2 * (mid - ss + 1);
        build(a, c1, ss, mid);
        build(a, c2, mid + 1, se);
        tree[id] = tree[c1] + tree[c2];
    }

    void modify(int i, int val, int id=0, int ss = 0, int se = -1) {
        if(se == -1) se += n;
        if(i < ss or i > se) return;
        if(ss == se) {
            tree[id] = val;
            return;
        }
        int mid = ss + se >> 1;
        int c1 = id + 1, c2 = id + 2 * (mid - ss + 1);
        modify(i, val, c1, ss, mid);
        modify(i, val, c2, mid + 1, se);
        tree[id] = tree[c1] +tree[c2];
    }

    Sum query(int l, int r, int id=0, int ss=0, int se=-1) {
        if(se == -1) se += n;
        if(r < ss or l > se) return 0;
        if(l <= ss and se <= r) {
            return tree[id];
        }
        int mid = ss + se >> 1;
        int c1 = id + 1, c2 = id + 2 * (mid - ss + 1);

        return query(l, r, c1, ss, mid) + query(l, r, c2, mid + 1, se);
    }
};


signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    int n,q;
    cin >> n >> q;
    vi x(n);
    arrput(x);

    segtree s(x);

    while(q--) {
        int t;
        cin >> t;
        if(t == 1) {
            int k, u;
            cin >> k >> u;
            s.modify(--k, u);
        } else {
            int a, b;
            cin >> a >> b;
            cout << s.query(--a, --b).l << endl;
        }
    }
}