// I failed to solve this question honestly. I didn't arrive at max 2 cuts, and I couldn't prove that any cut works. I read the solution just practicing implementation. No creds go to me for this question unfortunately, my solving 2400 streak broke now, it was going pretty good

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

int n;
vector<int> edges[(int)2e5 + 1];

vector<int> fibonacci;

int fibInd(int x) {
    int fi = -1;
    for(int i=0;i<sz(fibonacci);++i) {
        if(fibonacci[i] == x) {
            fi = i;
            break;
        }
    }
    return fi;
}

pii dfs(int x, int fi, int p=-1) {
    assert(fi - 2 >= 0);
    int sz = 1;
    for(auto nbr: edges[x]) if(nbr != p) {
        auto pr = dfs(nbr, fi, x);
        if(pr.first == -1) sz += pr.second;
        else return pr;
    }
    if(sz == fibonacci[fi-1]) {
        assert(p != -1);
        return {p, x};
    } else if(sz == fibonacci[fi - 2]) {
        assert(p != -1);
        return {x, p};
    }
    return {-1, sz};
}

bool recurse() {
    auto fi = fibInd(n);
    if(fi == -1) return false;
    if(fi < 2) return true;
    queue<pii> q;
    q.emplace(1, fi);
    while(sz(q)) {
        auto [node, fii] = q.front();
        q.pop();
        auto ret = dfs(node, fii);
        if(ret.first == -1) {
            return false;
        }

        if(fibonacci[fii - 2] > 2)
        q.emplace(ret.first, fii - 2);
        if(fibonacci[fii - 1] > 2)
        q.emplace(ret.second, fii - 1);

        vector<pii> pts{{ret.first, ret.second}, {ret.second, ret.first}};
        for(auto [fst, sec] : pts)
        for(int i=0;i<sz(edges[fst]);++i)
        if(sec == edges[fst][i]) {
            swap(edges[fst][i], edges[fst].back());
            edges[fst].pop_back(); //safe coz not a for range loop
        }
    }
    return true;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);

    int f0 = 1, f1 = 1;
    fibonacci.push_back(f0), fibonacci.push_back(f1);
    while(f1 < (int) 2e5 + 1) {
        f1 += f0;
        f0 = f1 - f0;
        fibonacci.push_back(f1);
    }

    cin >> n;
    rep(_, 0, n-1) {
        int u, v;
        cin >> u >> v;
        edges[u].push_back(v);
        edges[v].push_back(u);
    }

    cout(recurse());
}