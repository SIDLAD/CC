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

const signed VALMAX = (signed)5e4 + 1;

auto mobiusF() {
    // array<signed, VALMAX> mobius {};
    // mobius[1] = 1;
    // for(signed i=1;i<VALMAX;++i) if(mobius[i]) for(signed j=2 *i; j < VALMAX; j += i) 
    //     mobius[j] -= mobius[i];
    // return mobius;
    array<signed, VALMAX> mobius {};
    vector<signed> primes;
    bitset<VALMAX> is_comp{};
    mobius[1] = 1;
    for(signed i=2;i<VALMAX;++i) {
        if(!is_comp[i]) {
            primes.push_back(i);
            mobius[i] = -1;
        }
        for(auto p: primes) {
            if(1LL * i * p >= VALMAX) break;
            is_comp[i * p] = true;
            if(i % p == 0) {
                mobius[i * p] = 0;
                break;
            }
            mobius[i * p] = -mobius[i];
        }
    }
    return mobius;
}

auto factors(auto n) {
    signed i=2;
    vector<signed> f{1};
    for(; i * i < n; ++i) if(n % i == 0) f.push_back(i), f.push_back(n / i);
    if(i * i == n) f.push_back(i);
    return f;
}

auto mobius = mobiusF();

array<bitset<VALMAX>, VALMAX> bits;
array<bitset<VALMAX>, VALMAX> xorbs;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);

    bits[1] = xorbs[1] = 0b10;

    for(int i=2; i<VALMAX; ++i) {
        auto fs = factors(i);
        for(auto f: fs) if(mobius[f]) bits[i] ^= xorbs[f];

        bits[i] <<= 1;
        bits[i][1].flip();

        xorbs[i] = bits[i];
        for(auto f: fs) xorbs[f] ^= bits[i];

        // if(i <= 4) {
        //     cerr << "i:" << i << endl;

        //     for(int j=1;j<=10;++j) {
        //         for(int k=1;k<=10;++k)
        //             cerr << xorbs[j][k] << " ";
        //         cerr << endl;
        //     } cerr << endl;

        //     for(int j=1;j<=10;++j) {
        //         for(int k=1;k<=10;++k)
        //             cerr << bits[j][k] << " ";
        //         cerr << endl;
        //     } cerr << endl;
        // }
    }
    
    // for(int i=1;i<=20;++i) {for(int j=1;j<=20;++j) {
    //     cerr << bits[i][j] <<" ";
    //     }
    //     cerr << endl;
    // }

    partial_sum(bits.begin(), bits.end(), bits.begin(), [](auto a, auto b) {return a ^ b;});

    int T = 1;
    cin >> T;
    
    for(int TT = 1; TT <= T; ++TT)
    {
        int n, m;
        cin >> n >> m;
        cout << bits[m][n] << endl;
    }
}