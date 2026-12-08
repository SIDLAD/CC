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

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    int n, q;
    cin >> n >> q;
    vi tele(n + 1);
    for(int i=1;i<=n;++i) cin >> tele[i];

    vector<bool> inCircle(n + 1);
    vector<int> circleSize(n + 1);
    vector<int> circlePar(n + 1);
    vector<bool> inStack(n + 1);
    vector<int> component(n + 1);
    vector<int> tree(n + 1);
    vector<vi> redges(n + 1);
    for(int i=1;i<=n;++i) redges[tele[i]].push_back(i);

    int curCircleSz;

    auto dfs = [&](auto self, int node) -> int {
        if(inStack[node]) {
            component[node] = node;
            return node;
        }
        inStack[node] = true;
        int retVal = -1;
        if(!component[tele[node]]) {
            auto ret = self(self, tele[node]);
            if(ret != -1) {
                inCircle[node] = true;
                circlePar[node] = curCircleSz++;
            }   
            if(ret != node) retVal = ret;
        }
        if(inCircle[node]) tree[node] = node;
        else tree[node] = tree[tele[node]];
        component[node] = component[tele[node]];

        inStack[node] = false;
        return retVal;
    };

    for(int i=1;i<=n;++i) if(!component[i]) curCircleSz = 0, dfs(dfs, i);
    debug(component);
    debug(inCircle);
    debug(tree);

    int timer = 0;
    vector<pii> inOut(n + 1);
    vector<int> depth(n + 1);

    debug(redges);
    debug(circlePar);

    auto rdfs = [&](auto self, int node, int d=0) -> void {
        if(d and inCircle[node]) return;
        depth[node] = d;
        inOut[node].first = timer++;
        for(auto r: redges[node]) self(self, r, d + 1);
        inOut[node].second = timer++;
    };
    debug(depth);
    auto checkInOut = [&](int b, int a) -> bool {
        return inOut[b].first <= inOut[a].first and inOut[b].second >= inOut[a].second;
    };

    for(int i=1;i<=n;++i) if(tree[i] == i) {
        rdfs(rdfs, i);
    }

    while(q--) {
        int a, b;
        cin >> a >> b;
        // a --> b

        if(component[a] != component[b]) {
            cout << -1 << endl;
        }

        else if(!inCircle[b] and tree[a] != tree[b]) {
            cout << -1 << endl;
        }
        
        else if(inCircle[b]) {
            int ans = depth[a];
            int parMax = circlePar[component[a]] + 1;
            assert(b == tree[b]);
            ans += (circlePar[tree[a]] - circlePar[tree[b]] + parMax) % parMax;
            cout << ans << endl;
        }

        else {
            if(checkInOut(b, a)) cout << depth[a] - depth[b] << endl;
            else cout << -1 << endl;
        }
    }
}

