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

const int INF = 1e9;

struct comp {
  bool operator()(pair<int, int> a, pair<int, int> b) const {
    return a.second > b.second;
  }
};

int main() {
  int n, p;
  size_t k;
  cin >> n >> k >> p;
  vector<int> carsOrder(p);
  set<pair<int, int>, comp> cars;
  for (int i = 0; i < p; i++) {
    cin >> carsOrder[i];
  }
  vector<int> nextCar(p);
  vector<int> lastSeen(n + 1, INF);
  for (int i = p - 1; i >= 0; i--) {
    nextCar[i] = lastSeen[carsOrder[i]];
    lastSeen[carsOrder[i]] = i;
  }
  int ans = 0;
  for (int i = 0; i < p; i++) {
    if (cars.find({carsOrder[i], i}) != cars.end()) {
      cars.erase({carsOrder[i], i});
      cars.insert({carsOrder[i], nextCar[i]});
      continue;
    } else if (cars.size() < k) {
      ans++;
      cars.insert({carsOrder[i], nextCar[i]});
    } else {
      ans++;
      cars.erase(*cars.begin());
      cars.insert({carsOrder[i], nextCar[i]});
    }
  }
  cout << ans;
}