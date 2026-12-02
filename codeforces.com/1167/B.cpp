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

    map<int, set<int>> prod_pairs;
    vector<int> nums = {4, 8, 15, 16, 23, 42};

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            prod_pairs[nums[i] * nums[j]] = {nums[i], nums[j]};
        }
    }

    vector<int> res(6);
    int prod1, prod2, prod3, prod4;

    cout << "? 1 2" << endl;
    cin >> prod1;
    cout << "? 2 3" << endl;
    cin >> prod2;

    set_intersection(prod_pairs[prod1].begin(), prod_pairs[prod1].end(),
                     prod_pairs[prod2].begin(), prod_pairs[prod2].end(),
                     res.begin() + 1);

    prod_pairs[prod1].erase(res[1]);
    prod_pairs[prod2].erase(res[1]);
    res[0] = *prod_pairs[prod1].begin();
    res[2] = *prod_pairs[prod2].begin();

    cout << "? 4 5" << endl;
    cin >> prod3;
    cout << "? 5 6" << endl;
    cin >> prod4;

    set_intersection(prod_pairs[prod3].begin(), prod_pairs[prod3].end(),
                     prod_pairs[prod4].begin(), prod_pairs[prod4].end(),
                     res.begin() + 4);

    prod_pairs[prod3].erase(res[4]);
    prod_pairs[prod4].erase(res[4]);
    res[3] = *prod_pairs[prod3].begin();
    res[5] = *prod_pairs[prod4].begin();

    cout << "! ";
    for (auto x : res)
        cout << x << " ";

    cout << endl;

    return 0;
}
