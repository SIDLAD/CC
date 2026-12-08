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
    int T = 1;
    cin >> T;
    
    for(int TT = 1; TT <= T; ++TT)
    {
        int n, a, b;
        cin >> n >> a >> b;

        vector<vi> edges(n + 1);

        rep(_,0, n-1) {
            int u, v;
            cin >> u >> v;
            edges[u].push_back(v);
            edges[v].push_back(u);
        }

        vector<vi> extendedEdges(2 * n + 1);
        for(int i=1;i<=n;++i) {
            for(auto nbr: edges[i]) {
                extendedEdges[i].push_back(nbr + n);
                extendedEdges[i + n].push_back(nbr);
            }
            if(sz(edges[i]) == 1) {
                extendedEdges[i].push_back(i + n);
                extendedEdges[i + n].push_back(i);
            }
        }

        vi dista(2 * n + 1, -1), distb(2 * n + 1, -1);

        queue<pii> dist;
        dista[a] = 0;
        dist.emplace(a, 0);
        while(sz(dist)) {
            auto [x, d] = dist.front(); dist.pop();
            assert(dista[x] != -1);
            for(auto nbr: extendedEdges[x]) if(dista[nbr] == -1) {
                dista[nbr] = d + 1;
                dist.emplace(nbr, d + 1);
            }
        }

        distb[b] = 0;
        dist.emplace(b, 0);
        while(sz(dist)) {
            auto [x, d] = dist.front(); dist.pop();
            assert(distb[x] != -1);
            for(auto nbr: extendedEdges[x]) if(distb[nbr] == -1) {
                distb[nbr] = d + 1;
                dist.emplace(nbr, d + 1);
            }
        }

        int ans = INF;

        for(int i=1;i<=n;++i) if(sz(edges[i]) != 2) {
            ans = min({ans, max(dista[i], distb[i]), max(dista[i + n], distb[i + n])});
        } 

        cout << ans << endl;
    }
}