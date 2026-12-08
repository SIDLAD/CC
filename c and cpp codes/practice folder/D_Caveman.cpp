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
        int n, m;
        cin >> n >> m;
        vector<int> edges[n + 1];
        rep(_, 0, m) {
            int u, v;
            cin >> u >> v;
            edges[u].push_back(v);
            edges[v].push_back(u);
        }

        bool done = false;

        for(int i=1;i<=n;++i) if(sz(edges[i]) == 0) {
            cout << "Brain Melt" << endl;
            done = true;
            break;
        }

        if(done) continue;

        vector<bool> visited(n + 1);
        queue<int> nodes;
        nodes.push(1);
        visited[1] = true;
        while(sz(nodes)) {
            auto x = nodes.front(); nodes.pop();
            for(auto nbr: edges[x]) {
                if(!visited[nbr]) {
                    visited[nbr] = true;
                    nodes.push(nbr);
                }
            }
        }

        if(!*min_element(1 + all(visited))) {
            cout << "Many" << endl;
            continue;
        }

        int twomore = 0;
        for(int i=1;i<=n;++i) if(sz(edges[i]) > 1) twomore += 1;

        if(twomore > 1) {
            cout << "Many" << endl;
            continue;
        }

        cout << "2" << endl;
    }
}