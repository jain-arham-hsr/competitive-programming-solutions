#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef unsigned __int128 u128;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

// stack<T> is backed by vector instead of deque (faster)
template <typename T, typename C = vector<T>> using vstack = std::stack<T, C>;
#define stack vstack

ostream &operator<<(ostream &os, i128 x) {
    if (x < 0) {
        os << '-';
        x = -x;
    }
    if (x > 9)
        os << (i128)(x / 10);
    return os << (int)(x % 10);
}

ostream &operator<<(ostream &os, u128 x) {
    if (x > 9)
        os << (u128)(x / 10);
    return os << (int)(x % 10);
}

template <typename A, typename B>
ostream &operator<<(ostream &os, const pair<A, B> &p) {
    return os << "(" << p.first << ", " << p.second << ")";
}

ostream &operator<<(ostream &os, const string &s) {
    for (char c : s)
        os << c;
    return os;
}

template <typename T, typename = typename T::iterator>
ostream &operator<<(ostream &os, const T &c);

template <typename... Ts>
ostream &operator<<(ostream &os, const tuple<Ts...> &t) {
    os << "(";
    apply(
        [&](auto &...x) {
            bool f = true;
            ((os << (f ? f = false, "" : ", ") << x), ...);
        },
        t);
    return os << ")";
}

template <typename T>
auto operator<<(ostream &os, const T &x) -> decltype(x._fields(), os) {
    return os << x._fields();
}

template <typename T, typename C>
ostream &operator<<(ostream &os, stack<T, C> s) {
    vector<T> v;
    for (; !s.empty(); s.pop())
        v.push_back(s.top());
    reverse(all(v));
    return os << v;
}

template <typename T, typename C>
ostream &operator<<(ostream &os, queue<T, C> q) {
    os << "{";
    for (bool f = true; !q.empty(); q.pop())
        os << (f ? f = false, "" : ", ") << q.front();
    return os << "}";
}

template <typename T, typename C, typename Cmp>
ostream &operator<<(ostream &os, priority_queue<T, C, Cmp> pq) {
    os << "{";
    for (bool f = true; !pq.empty(); pq.pop())
        os << (f ? f = false, "" : ", ") << pq.top();
    return os << "}";
}

template <typename T, typename> ostream &operator<<(ostream &os, const T &c) {
    os << "{";
    bool f = true;
    for (auto &x : c)
        os << (f ? f = false, "" : ", ") << x;
    return os << "}";
}

void debug_out() { cerr << "\n"; }
template <typename H, typename... T> void debug_out(H &&h, T &&...t) {
    cerr << h;
    if constexpr (sizeof...(t))
        cerr << ", ";
    debug_out(forward<T>(t)...);
}

#ifdef DEBUGGER
#define watch(...)                                                             \
    cerr << __func__ << ":" << __LINE__ << " | " << #__VA_ARGS__ << " = ",     \
        debug_out(__VA_ARGS__)
#else
#define watch(...) ((void)0)
#endif

#define FIELDS(...)                                                            \
    auto _fields() const { return tie(__VA_ARGS__); }                          \
    template <typename O> bool operator<(const O &o) const {                   \
        return _fields() < o._fields();                                        \
    }                                                                          \
    template <typename O> bool operator>(const O &o) const {                   \
        return _fields() > o._fields();                                        \
    }                                                                          \
    template <typename O> bool operator==(const O &o) const {                  \
        return _fields() == o._fields();                                       \
    }                                                                          \
    template <typename O> bool operator!=(const O &o) const {                  \
        return _fields() != o._fields();                                       \
    }

// ==================================================================== //

int PRIM_DIAG_SLOPE = -1;
int SEC_DIAG_SLOPE = 1;

struct Comb {
    // Needs: answer fits in long long
    long long nPr(long long n, long long r) {
        if (r < 0 || r > n)
            return 0;
        long long res = 1;
        for (long long i = 0; i < r; i++)
            res *= n - i;
        return res;
    }

    long long nCr(long long n, long long r) {
        if (r < 0 || r > n)
            return 0;
        r = min(r, n - r);
        long long res = 1;
        for (long long i = 1; i <= r; i++) {
            long long g = gcd(res, i);
            res = res / g * ((n - r + i) / (i / g));
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    Comb comb;

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        map<ll, int> prim_diag_y_int;
        map<ll, int> sec_diag_y_int;
        map<ll, int> hor_y_int;
        map<ll, int> ver_x_int;

        for (int i = 0; i < n; i++) {
            int x, y;
            cin >> x >> y;
            prim_diag_y_int[y - PRIM_DIAG_SLOPE * x]++;
            sec_diag_y_int[y - SEC_DIAG_SLOPE * x]++;
            hor_y_int[y]++;
            ver_x_int[x]++;
        }

        ll res = 0;

        for (auto x : prim_diag_y_int) {
            res += comb.nPr(x.second, 2);
        }
        for (auto x : sec_diag_y_int) {
            res += comb.nPr(x.second, 2);
        }
        for (auto x : hor_y_int) {
            res += comb.nPr(x.second, 2);
        }
        for (auto x : ver_x_int) {
            res += comb.nPr(x.second, 2);
        }

        cout << res << "\n";
    }
    return 0;
}
