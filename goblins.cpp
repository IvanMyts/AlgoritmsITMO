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

int main() {
  int n, x;
  char c;
  cin >> n;
  deque<int> goblins1, goblins2;
  for (int i = 0; i < n; i++) {
    cin >> c;
    if (c == '+') {
      cin >> x;
      goblins1.push_back(x);
    }
    if (c == '-') {
      cout << goblins2.front() << '\n';
      goblins2.pop_front();
    }
    if (c == '*') {
      cin >> x;
      goblins2.push_back(x);
    }
    if (goblins1.size() > goblins2.size()) {
      goblins2.push_back(goblins1.front());
      goblins1.pop_front();
    }
    if (goblins2.size() > goblins1.size() + 1) {
      goblins1.push_front(goblins2.back());
      goblins2.pop_back();
    }
  }
}