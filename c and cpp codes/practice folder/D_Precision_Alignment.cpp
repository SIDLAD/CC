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
    LLONG_MAX/ 4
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
        int n, k;
        cin >> n >> k;
        vector<array<int,3>> inp(n);
        for(int i=0;i<n;++i)
            cin >> inp[i][0] >> inp[i][1] >> inp[i][2];

        sort(all(inp), [](auto a, auto b) {return a[0] + a[1] + a[2] < b[0] + b[1] + b[2];});

        int lo = accumulate(all(inp[0]), 0ll);
        int hi = INF;
        while(hi - lo > 1) {
            int mid = lo + hi >> 1;
            int cnt = 0;
            for(auto [a, b, c]: inp) {
                if(a + b + c >= mid) continue;
                if(a == b and b == c) {cnt = k + 1; break;}
                int r = (a > b or b > c) ? 0 : min(b - a, c - b) + 1;
                cnt += 2 * r + mid - (a + b + c);
                if(cnt > INF) cnt = INF;
            }
            if(cnt > k) hi = mid;
            else lo = mid;
        }

        cout << lo << endl;
    }
}