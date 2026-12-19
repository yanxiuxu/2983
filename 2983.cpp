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
    int n = 0., m = 0,k = 0;
    std::cin >> n >> m >> k;
    std::vector<std::vector<int>> grid(n + 1,std::vector<int>(m + 1, -1145));
    std::vector<std::vector<int>> f(n + 1,std::vector<int>(m + 1, -1145));
    std::vector<std::vector<std::vector<int>>> d(n + 1,std::vector<std::vector<int>>(m + 1,std::vector<int>(k + 1,0)));
    for(int i = 1;i <= n;i ++){
        for(int j = 1;j <= m;j ++){
            std::cin >> grid[i][j];
        }
    }
    f[0][1] = grid[1][1];
    update(grid[1][1],d[0][1]);
    for(int i = 1;i <= n;i ++){
        for(int j = 1;j <= m;j ++){
            if(f[i - 1][j] + d[i - 1][j][k] > f[i][j - 1] + d[i][j - 1][k]){
                f[i][j] = f[i - 1][j];
                d[i][j] = d[i - 1][j];
            }else{
                f[i][j] = f[i][j - 1];
                d[i][j] = d[i][j - 1];
            }
            update(grid[i][j],d[i][j]);
            f[i][j] += grid[i][j];
        }
    }
    std::cout << f[n][m] + d[n][m][k];
    return 0;
}
