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

int n, m;
int x, y;
int w[(int)1e5 + 1];
vi mp[(int)1e5 + 1];
vi available;
vi reverseO;
pii xy[(int)2e5 + 1];
bool taken[(int) 2e5 + 1] {};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    cin >> n >> m;
    for(int i=1;i<=n;++i) cin >> w[i];
    rep(i, 1, m + 1) {
        cin >> x >> y;
        xy[i] = {x, y};
        mp[x].push_back(i), mp[y].push_back(i);
        w[x] --, w[y] --;
    }

    rep(i, 1, n + 1) {
        if(w[i] >= 0) for(auto x: mp[i]) available.push_back(x);
    }

    while(sz(available)) {
        auto x = available.back(); available.pop_back();
        if(taken[x]) continue;
        taken[x] = true;
        reverseO.push_back(x);
        if(++w[xy[x].first] == 0) for(auto y: mp[xy[x].first]) available.push_back(y);
        if(++w[xy[x].second] == 0) for(auto y: mp[xy[x].second]) available.push_back(y);  
    }

    if(sz(reverseO) == m) {
        cout << "ALIVE" << endl;
        reverse(all(reverseO));
        arrprint(reverseO);
    } else {
        cout << "DEAD" << endl;
    }
}