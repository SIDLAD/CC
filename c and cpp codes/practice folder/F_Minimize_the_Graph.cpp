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

struct fenwick {
    int n;
    vi f;
    fenwick(const vi& v) : f(v), n(sz(v)) {
        for(int i=0;i <n;++i) if((i | i + 1) < n)
            f[i|i + 1] += f[i];
    }

    fenwick(int n): fenwick(vi(n)) {}

    int sum(int i) {
        int s = 0;
        for(i ++; i-->0; i &= i + 1) {
            s += f[i];
        }
        return s;
    }

    void update(int i, int delta) {
        for(; i < n; i |= i + 1)
            f[i] += delta;
    }

    int sum(int l, int r) {
        assert(l and r);
        return sum(r) - sum(l - 1);
    }
};

struct segtree {

    int n;
    vi st;
    segtree(int n) : n(n), st(2 * n) { }
    
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    int T = 1;
    cin >> T;
    
    // fenwick f(vi({1, 2, 3, 4, 5, 6, 7}));
    // assert(f.sum(5) == 21);
    // f.update(3, -5);
    // assert(f.sum(5) == 21 - 5);
    // assert(f.sum(5, 6) == 6 + 7);

    for(int TT = 1; TT <= T; ++TT)
    {
        int n;
        cin >> n;

        vector<pii> ranges(n + 1);
        vector<pair<pii, int>> rngExt;

        vector<vi> starts(n + 1), ends(n + 1);
        set<int> active;

        vi minNxt(n + 1, -1);

        for(int i=2;i<=n;++i) {
            cin >> ranges[i].first >> ranges[i].second;
            rngExt.emplace_back(ranges[i], i);
            starts[ranges[i].first].push_back(i);
            ends[ranges[i].second].push_back(i);
        }

        fenwick f(n + 1);
        int ans = 0;

        for(int i=1;i<=n;++i) {
            for(auto e: starts[i]) active.insert(e);
            if(sz(active)) minNxt[i] = *active.begin(), f.update(minNxt[i], 1);
            for(auto e: ends[i]) active.erase(e);
        }

        sort(all(rngExt));
        int curL = 0;
        for(auto [rng, i] : rngExt) {
            auto [l, r] = rng;
            while(curL < l) {
                if(minNxt[curL] != -1) {
                    f.update(minNxt[curL], -1);
                }

                curL++;
            }

            ans += r - l + 1 - f.sum(l, r);
        }

        cout << ans << endl;
    }
}