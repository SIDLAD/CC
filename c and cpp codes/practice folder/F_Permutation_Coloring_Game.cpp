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

// #define int long long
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

void solveKp1(vi groups, int k, int n) {
    int kp1 = 0;
    debug(groups);
    for(auto e: groups) if(e == k + 1) kp1 ++;

    if(kp1 > 1) {
        cout << "Bob" << endl;
        return;
    }

    int mt = 0;
    for(auto e: groups) if(e > 1 and e <= k) mt += e;
    debug(mt);
    if(mt > k) {
        cout << "Bob" << endl;
        return;
    }

    // The following lines were wrong because: Flattening does not work here!

    // int ones = n - k - 1;
    // if(ones % (k + 1) == 0) cout << "Bob" << endl;
    // else cout << "Alice" << endl;

    //Alice has to take at least mt, which means he is left with k - mt to reach (k + 1) divisible number

    int rem1 = (n - mt) % (k + 1);
    int rem2 = k - mt;
    debug(rem1, rem2);
    if(rem2 >= rem1 and rem1 + mt != 0) cout << "Alice" << endl;
    else cout << "Bob" << endl;

    return;
}

#define vvi vector<vi> 
#define vvvi vector<vvi> 

void solve(vi groups, int n, int k) {

    vvvi dp(sz(groups) + 1, vvi(k + 1, vi(k + 1, INF)));
    dp[0][0][0] = 0;

    for(int i=0;i<sz(groups); ++i) {
        for(int j=0; j <= k;++j) for(int l=0; l <= k; ++l) {
            // Meaning of the states: j=> tokens used by alice, l => cycles selected for bob
            // if alice buys the next row:

            if(j + groups[i] <= k)
            dp[i+1][j + groups[i]][l] = min(dp[i + 1][j + groups[i]][l], dp[i][j][l]);

            if(l < k)
            dp[i + 1][j][l + 1] = min(dp[i + 1][j][l + 1], dp[i][j][l] + groups[i] - 1);

        }
    }

    int x = INF;
    for(int i=0;i<=k;++i) for(int j=0;j<=k;++j) x = min(x, dp[sz(groups)][i][j]);
    for(int i=0;i<=sz(groups); ++i) for(int j=0;j<=k;++j) x = min(x, dp[i][j][k]);
    if(x <= k) cout << "Alice" << endl;
    else cout << "Bob" << endl;
}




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
        debug();
        debug(TT);
        int n,k;
        cin >> n >> k;
        vi v(n);
        arrput(v);

        vi groups;
        vector<bool> visited(n);
        for(int i=0;i<n;++i) if(!visited[i]) {
            int cur = i;
            groups.push_back(1);
            visited[cur] = true;
            while(!visited[v[cur]-1]) {
                cur = v[cur] - 1, groups.back() += 1;
                visited[cur] = true;
            }
        }

        assert(*min_element(all(visited)));
        assert(accumulate(all(groups), 0ll) == n);
        if(*max_element(all(groups)) > k + 1) {
            cout << "Bob" << endl;
            continue;
        }

        if(k == 1) {
            if(
                *max_element(all(groups)) == 1
                or
                accumulate(groups.begin(), groups.end(), 0, [](auto a, auto b) {return a ^ b;}) & 1
            ) cout << "Alice" << endl;
            else cout << "Bob" << endl;
            continue;
        }

        if(*max_element(all(groups)) == k + 1) {
            solveKp1(groups, k, n);
            continue;
        }

        sort(all(groups));
        reverse(all(groups));
        solve(groups, n, k);
    }
}