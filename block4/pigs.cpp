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

int n, x;
vector<int> graph[101];
int color[101];
pair<int, int> timeout[101];
vector<int> condansatedGraph[101];

bool used[101];

int tim = 0;

void dfs(int v) {
  used[v] = true;
  for (int ver : graph[v]) {
    if (!used[ver]) {
      dfs(ver);
    }
  }
  timeout[v].first = tim++;
}

void dfs2(int v, int colorCur) {
  color[v] = colorCur;
  for (int i : graph[v]) {
    if (color[i] == -1) {
      dfs2(i, colorCur);
    }
  }
}

bool comp(pair<int, int>& a, pair<int, int>& b) {
  // error: code should be clang-formatted [-Wclang-format-violations]
  return a.first > b.first;
}

int main() {
  int n, x;
  cin >> n;

  for (int i = 1; i <= n; i++) {
    timeout[i].first = -1;
    timeout[i].second = i;
    color[i] = -1;
  }

  for (int i = 1; i <= n; i++) {
    cin >> x;
    graph[x].push_back(i);
  }

  for (int i = 1; i <= n; i++) {
    if (!used[i]) {
      used[i] = true;
      dfs(i);
    }
  }

  sort(timeout + 1, timeout + n + 1, comp);

  int colorAmount = 0;
  for (int i = 1; i <= n; i++) {
    if (color[timeout[i].second] == -1) {
      dfs2(timeout[i].second, ++colorAmount);
    }
  }
  cout << colorAmount;
}
