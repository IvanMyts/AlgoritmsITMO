#include <algorithm>
#include <cmath>
#include <deque>
#include <iomanip>
#include <iostream>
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

int main() {
  int n, x;
  cin >> n;
  int last = -1, last_last = -2, ansl = 0, ansr = 0, curl = 0;
  for (int i = 0; i < n; i++) {
    cin >> x;
    if (last != last_last || last != x) {
      if (i - curl > ansr - ansl) {
        ansr = i;
        ansl = curl;
      }
    } else {
      curl = i - 1;
    }
    last_last = last;
    last = x;
  }
  cout << ansl + 1 << ' ' << ansr + 1;
  // CHECK
}
