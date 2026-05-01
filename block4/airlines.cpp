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
vector<pair<int, int>> transGraph[1001];
bool used[1001];

void dfs(int v, int k) {
  used[v] = true;
  for (pair<int, int> vert : graph[v]) {
    if (vert.second <= k && !used[vert.first]) {
      dfs(vert.first, k);
    }
  }
}

void dfsTrans(int v, int k) {
  used[v] = true;
  for (pair<int, int> vert : transGraph[v]) {
    if (vert.second <= k && !used[vert.first]) {
      dfsTrans(vert.first, k);
    }
  }
}

bool check(int k) {
  for (int i = 0; i < n; i++) {
    used[i] = false;
  }
  dfs(0, k);
  for (int i = 0; i < n; i++) {
    if (!used[i]) {
      return false;
    }
  }

  for (int i = 0; i < n; i++) {
    used[i] = false;
  }

  dfsTrans(0, k);
  for (int i = 0; i < n; i++) {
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
      cin >> x;
      if (i == k) {
        continue;
      }
      maxim = max(maxim, x);
      graph[i].push_back(pair<int, int>(k, x));
      transGraph[k].push_back(pair<int, int>(i, x));
    }
  }
  cout << bin_search(-1, maxim + 1);
}
