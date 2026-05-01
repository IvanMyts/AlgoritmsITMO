#include <algorithm>
#include <cmath>
#include <deque>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <string>
#include <vector>
#define ll long long

using namespace std;

vector<int> graph[101];
int color[101];

bool dfs(int v, int colorCur) {
  color[v] = colorCur;
  for (int vert : graph[v]) {
    if (color[vert] == colorCur) {
      return false;
    }
    if (color[vert] == -1 && !dfs(vert, (colorCur + 1) % 2)) {
      return false;
    }
  }
  return true;
}

int main() {
  for (int i = 0; i < 101; i++) {
    color[i] = -1;
  }
  int n, m, x, y;
  cin >> n >> m;
  for (int i = 0; i < m; i++) {
    cin >> x >> y;
    graph[x].push_back(y);
    graph[y].push_back(x);
  }
  bool ans = true;
  for (int i = 1; i <= n; i++) {
    if (color[i] == -1) {
      ans *= dfs(i, 1);
    }
  }
  if (ans) {
    cout << "YES";
  } else {
    cout << "NO";
  }
}
