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

const int MAXN = (int)1e5 + 1;
int n, m;
int u, v;
int p[2* MAXN];
int l[MAXN];
int lval[2* MAXN]{};
int toposort[MAXN];
int sz[2*MAXN]{};
int tot[2*MAXN]{};
unordered_map<int, int> lcount[2*MAXN];
vi edges[2*MAXN];
vi subEdges[2*MAXN];
int index_ = 0;

void dfs1(int x=1, int par=0) {
    toposort[index_++] = x;
    if(!par) l[x] = 0;
    else l[x] = l[par] + 1;
    for(auto nbr: edges[x]) if(par != nbr) {
        p[nbr] = x;
        dfs1(nbr, x);
    }
}

void dfs2(int x=1, int par=0) {
    if(x > n) par = x;
    for(auto nbr: edges[x]) {
        assert(par != nbr);
        if(nbr > n) subEdges[par].push_back(nbr);
        else lcount[par][l[nbr]] ++;
        dfs2(nbr, par);
    }
}

int type, L, Y, X;

void update() {
    lval[L] += Y;
    auto get = [](int i, int L) {
        if(lcount[i].contains(L)) return lcount[i][L];
        return 0ll;
    };
    for(int i=n + 1; i <= index_; ++i) tot[i] += Y * get(i, L);
}

int solve(int x) {
    int ans = 0;
    if(x > n) {
        ans += tot[x];
        for(auto nbr: subEdges[x]) ans += solve(nbr);
    } else {
        ans += lval[l[x]];
        for(auto nbr: edges[x]) ans += solve(nbr);
    }
    return ans;
}

constexpr int B = 350;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    cin >> n >> m;
    rep(i,0,n-1) {
        cin >> u >> v;
        edges[u].push_back(v);
        edges[v].push_back(u);
    }

    dfs1();
    assert(index_ == n);
    reverse(toposort, toposort + n);

    vi tmp;
    vi newEdges;
    int sum;
    for(int i=0;i<n;++i) {
        int x = toposort[i];
        sz[x] = 1;
        sum = 0;
        for(auto nbr: edges[x]) if(nbr != p[x]) {
            sz[x] += sz[nbr];
            sum += sz[nbr];
            tmp.push_back(nbr);
            if(sum >= B) {
                ++index_;
                while(sz(tmp)) 
                    edges[index_].push_back(tmp.back()),
                    p[tmp.back()] = index_,
                    tmp.pop_back();
                newEdges.push_back(index_);
                p[index_] = x;
                sz[x] -= sum;
                sum = 0;
            }
        }
        while(sz(tmp))
            newEdges.push_back(tmp.back()),
            assert(p[tmp.back()] == x),
            tmp.pop_back();
        edges[x] = exchange(newEdges, {});
    }
    dfs2();

    while(m--) {
        cin >> type;
        if(type == 1) {
            cin >> L >> Y;
            update();
        }
        else {
            cin >> X;
            cout << solve(X) << endl;
        }
    }
}