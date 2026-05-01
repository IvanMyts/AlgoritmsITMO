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

#define INF INT_MAX
#define ll long long

using namespace std;

// проверяет, можно ли разместить оставшихся коров на расстоянии не меньше
// distance
bool check(int distance, vector<int>& stoila, int remaining_cows) {
  int last_cow = -distance;
  for (size_t i = 0; i < stoila.size(); i++) {
    if (stoila[i] - last_cow >= distance) {
      last_cow = stoila[i];
      remaining_cows--;
    }
  }
  if (remaining_cows > 0) {
    return false;
  }
  return true;
}

int bin_search(int l, int r, vector<int>& a, int cows) {
  if (r - l == 1) {
    return l;
  }
  int m = (l + r) / 2;
  if (check(m, a, cows)) {
    return bin_search(m, r, a, cows);
  } else {
    return bin_search(l, m, a, cows);
  }
}

int main() {
  int n, m;
  cin >> n >> m;
  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }
  cout << bin_search(0, a[a.size() - 1], a, m) << "\n";
}
