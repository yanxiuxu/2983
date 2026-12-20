#include <bits/stdc++.h>

using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;

int max(int a,int b){
    return (a > b)? a : b;
}

int min(int a,int b){
    return (a < b)? a : b;
}

void update(const int &n,std::vector<int> &k){
    if(n > k[0]){
        int t = k.size();
        k[t - 1] = k[t - 1] - k[0] + n;
        k[0] = n;
        std::sort(k.begin(),k.end());
        return;
    }
    return;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0, k = 0;
    std::cin >> n >> m >> k;

    std::vector<std::vector<int>> grid(n + 1, std::vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            std::cin >> grid[i][j];
        }
    }

    const int NEG = -1;

    std::vector<std::vector<std::vector<int>>> d(
        n + 1,
        std::vector<std::vector<int>>(m + 1, std::vector<int>(k + 1, NEG))
    );

    for (int t = 0; t <= k; t++) {
        if (t == 0) {
            d[1][1][t] = grid[1][1];
        } else {
            d[1][1][t] = 2 * grid[1][1];
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (i == 1 && j == 1) continue;

            for (int t = 0; t <= k; t++) {
                if (i > 1 && d[i - 1][j][t] != NEG) {
                    d[i][j][t] = max(d[i][j][t], d[i - 1][j][t] + grid[i][j]);
                }
                if (j > 1 && d[i][j - 1][t] != NEG) {
                    d[i][j][t] = max(d[i][j][t], d[i][j - 1][t] + grid[i][j]);
                }

                if (t > 0) {
                    if (i > 1 && d[i - 1][j][t - 1] != NEG) {
                        d[i][j][t] = max(d[i][j][t], d[i - 1][j][t - 1] + 2 * grid[i][j]);
                    }
                    if (j > 1 && d[i][j - 1][t - 1] != NEG) {
                        d[i][j][t] = max(d[i][j][t], d[i][j - 1][t - 1] + 2 * grid[i][j]);
                    }
                }
            }
        }
    }

    std::cout << d[n][m][k] << '\n';
    return 0;
}
