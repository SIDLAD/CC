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

int c[(int) 1e5 + 1];
int n, m, x, y, v, k;
vector<int> edges[(int)1e5 + 1];

vector<pii> queries[(int)1e5 + 1];
int ans[(int) 1e5 + 1];

struct node {
    vi suf = vi(1);
    unordered_map<int, int> colorCnt;
    int tot = 0;

    void add(int c) {
        auto val = ++colorCnt[c];
        assert(sz(suf) >= val);
        if(sz(suf) == val) suf.emplace_back();
        suf[val] += 1;
        ++tot;
    }

    void merge(node&& other) {
        if(other.tot > this->tot)
            swap(other, *this);
        for(auto [k, v]: other.colorCnt) {
            for(int i=colorCnt[k] + 1; i <= colorCnt[k] + v; ++i) {
                if(sz(suf) == i) suf.emplace_back();
                suf[i] += 1;
            }
            colorCnt[k] += v;
        }
        this->tot += other.tot;
    }
};

node solve(int x=1, int p=-1) {
    node cur;
    cur.add(c[x]);
    for(auto nbr: edges[x]) if(nbr != p)
        cur.merge(solve(nbr, x));
    for(auto [cnt, ind]: queries[x]) ans[ind] = sz(cur.suf) <= cnt ? 0 : cur.suf[cnt];
    return cur;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    cin >> n >> m;
    rep(i, 1, n + 1) cin >> c[i];
    rep(i,0,n-1) {
        cin >> x >> y;
        edges[x].push_back(y);
        edges[y].push_back(x);
    }

    rep(i, 0, m) {
        cin >> v >> k;
        queries[v].emplace_back(k, i);
    }

    debug(solve().suf);
    rep(i, 0, m) cout << ans[i] << endl;
}