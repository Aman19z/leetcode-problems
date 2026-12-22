
class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll eval(ll x) const {
            return m * x + b;
        }
    };

    vector<Line> hull;
    int head = 0;

    bool bad(Line a, Line b, Line c) {
        return (__int128)(c.b - a.b) * (a.m - b.m)
             <= (__int128)(b.b - a.b) * (a.m - c.m);
    }

    void addLine(ll m, ll b) {
        Line cur = {m, b};

        while ((int)hull.size() - head >= 2 &&
               bad(hull.back(), cur,
                   hull[hull.size() - 2])) {
            // handled below by standard hull insertion
            break;
        }

        while ((int)hull.size() - head >= 2) {
            Line a = hull[hull.size() - 2];
            Line bLine = hull.back();

            if (!bad(a, bLine, cur))
                break;

            hull.pop_back();
        }

        hull.push_back(cur);
    }

    ll query(ll x) {
        while (head + 1 < (int)hull.size() &&
               hull[head + 1].eval(x) <= hull[head].eval(x)) {
            ++head;
        }

        return hull[head].eval(x);
    }

    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> P(n + 1, 0), C(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        vector<ll> dp(n + 1, 0);

        hull.clear();
        head = 0;

        addLine(0, 0);

        for (int i = 1; i <= n; ++i) {
            ll best = query(P[i]);

            dp[i] = P[i] * C[i]
                  + 1LL * k * C[n]
                  + best;

            addLine(-C[i],
                    dp[i] - 1LL * k * C[i]);
        }

        return dp[n];
    }
};
