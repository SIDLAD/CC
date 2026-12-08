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
int a[(int) 5e5 + 1]{};
int pre[(int) 5e5 + 1]{};
int prepre[(int)5e5 + 2]{};
int x;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    cin >> n;
    int fh = (n + 1) / 2;
    int sh = n / 2;
    assert(fh + sh == n);
    for(int i=1;i<= fh; ++i) {
        cin >> a[i];
    }
    cin >> x;
    int tot = (accumulate(a + 1, a + 1 + fh, 0ll)) + x * sh;
    if(tot > 0) {
        cout << n << endl;
        return 0;
    }

    if(x == 0) {
        cout << -1 << endl;
        return 0;
    } else if(x < 0) {
        for(int i=fh;i;--i) {
            pre[i] = pre[i + 1] + a[i];
            auto ll = n - i + 2;
            prepre[ll] ++;
            debug(i, ll, n);
            if(pre[i] > 0) {
                int q = (pre[i] - 1) / (-x);
                auto ul = min(n - i + 1, fh - i + 1 + q);
                prepre[fh - i + 1] ++;
                prepre[ul + 1] --;
                debug(i, fh - i + 1, ul);
            }
        }
        partial_sum(prepre + 1, prepre + 1 + n, prepre + 1);
        int k = -1;
        for(int i=sh + 1;i<=n;++i) if(prepre[i] == fh) {
            k = i;
            break;
        }
        cout << k << endl;
        return 0;

    } else {
        cout << -1 << endl;
        return 0;
    }
}