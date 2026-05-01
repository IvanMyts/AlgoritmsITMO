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

int main() {
  ll a, b, c, d, k;
  cin >> a >> b >> c >> d >> k;

  for (ll i = 0; i < k; ++i) {
    ll start_a = a;
    a = a * b;
    a = a - c;
    if (a <= 0) {
      a = 0;
      break;
    }
    if (a > d) {
      a = d;
    }
    if (a == start_a) {
      break;
    }
  }
  cout << a;
}
