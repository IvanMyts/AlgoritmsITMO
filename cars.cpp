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
  int n, k;
  cin >> n >> k;
  vector<ll> vec(n);
  ll sum = 0;
  for (int i = 0; i < n; i++) {
    cin >> vec[i];
    sum += vec[i];
  }
  sort(vec.begin(), vec.end(), greater<ll>());
  for (int i = k - 1; i < n; i += k) {
    sum -= vec[i];
  }
  cout << sum;
}