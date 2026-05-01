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

int n;
vector<pair<int, int>> graph[1001];
bool used[1001];

bool dfs(int v, int k) {
  for (pair<int, int> vert : graph[v]) {
    if (vert.second >= k && !used[vert.first]) {
      used[vert.first] = true;
      dfs(vert.first, k);
    }
  }
}

bool check(int k) {
  for (int i = 0; i < n; i++) {
    used[i] = false;
  }
  dfs(0, k);
  for (int i = 1; i < n; i++) {
    if (!used[i]) {
      return false;
    }
  }
  return true;
}

int bin_search(int l, int r) {
  if (r - l == 1) {
    return r;
  }
  int mid = (l + r) / 2;
  if (check(mid)) {
    return bin_search(l, mid);
  } else {
    return bin_search(mid, r);
  }
}

int main() {
  int x;
  int maxim = 0;
  cin >> n;
  for (int i = 0; i < n; i++) {
    for (int k = 0; k < n; k++) {
      if (i == k) {
        continue;
      }
      cin >> x;
      maxim = max(maxim, x);
      graph[i].push_back(pair<int, int>(k, x));
    }
  }
  cout << bin_search(0, maxim + 1);
}
