#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef unsigned __int128 u128;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (auto &x : a)
            cin >> x;

        if (n == 1) {
            cout << a[0] << "\n";
            continue;
        }

        vector<int> pref_min(n);
        vector<int> pref_max(n);
        vector<int> suff_min(n);
        vector<int> suff_max(n);

        pref_min[1] = a[1];
        pref_max[1] = a[1];
        for (int i = 2; i < n; i++) {
            pref_min[i] = min(pref_min[i - 1], a[i]);
            pref_max[i] = max(pref_max[i - 1], a[i]);
        }

        suff_min[n - 2] = a[n - 2];
        suff_max[n - 2] = a[n - 2];
        for (int i = n - 3; i >= 0; i--) {
            suff_min[i] = min(suff_min[i + 1], a[i]);
            suff_max[i] = max(suff_max[i + 1], a[i]);
        }

        if (n % 2 == 1) {
            cout << pref_max[n - 2] << "\n";
            continue;
        }

        ll res = 0;

        for (int i = 0; i < n - 1; i++) {
            if ((i + 1) % 2 == 0)
                continue;

            int left_len = i + 1;
            int right_len = n - 1 - i;

            int left_min, right_min, left_max, right_max;
            if (left_len == 1) {
                left_min = a[0];
                left_max = a[0];
            } else {
                left_min = pref_min[i - 1];
                left_max = pref_max[i - 1];
            }

            if (right_len == 1) {
                right_min = a[n - 1];
                right_max = a[n - 1];
            } else {
                right_min = suff_min[i + 2];
                right_max = suff_max[i + 2];
            }

            res = max(res, abs((long long)right_max - (long long)left_min));
            res = max(res, abs((long long)left_max - (long long)right_min));
        }

        cout << res << "\n";
    }
    return 0;
}
