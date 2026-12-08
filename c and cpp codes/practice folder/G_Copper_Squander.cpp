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

struct dsu {
    int n;
    vector<int> p;
    
    dsu(int n): n(n + 1), p(n + 1, -1) {}

    int get(int x) {
        if(p[x] < 0) return x;
        return p[x] = get(p[x]);
    }

    bool join(int u, int v) {
        u = get(u), v = get(v);
        if(u == v) return false;
        if(p[u] > p[v]) swap(u, v);
        p[u] += p[v], p[v] = u;
        return true;
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    int T = 1;
    cin >> T;
    
    for(int TT = 1; TT <= T; ++TT)
    {
        int n, m, q;
        cin >> n >> m >> q;
        dsu dsu(n);
        vector<array<int,3>> wtlst;

        while(m--) {
            int u, v, d;
            cin >> u >> v >> d;
            wtlst.push_back(array{d, v, u});
        }

        sort(all(wtlst));
        int exc = 0;
        int ecnt = 0;
        vi wts;

        for(auto [d, v, u]: wtlst) {
            if(dsu.join(u, v)) ecnt += 1, wts.push_back(d);
            else exc += d;
        }

        reverse(all(wts));
        int cntx = n - 1 - ecnt;
        vector<int> pre(all(wts));
        partial_sum(all(pre), pre.begin());

        while(q--) {
            int x;
            cin >> x;
            debug(x);

            int ll = -1, ul = sz(wts);
            while(ul - ll > 1) {
                int mid = ll + ul >> 1;
                if(wts[mid] > (int)(cntx + mid + 1) * x) ll = mid;
                else ul = mid;
            }

            auto ans = exc - (int)(cntx + ll + 1) * (cntx + ll + 2) / 2 * x;
            if(ll != -1) ans += pre[ll];

            cout << (int) ans << " ";
        }
        cout << endl;
        debug();
    }
}