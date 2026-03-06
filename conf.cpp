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
  map<string, ll> vars;
  vector<pair<string, ll>> history;
  vector<int> markers;

  string s;
  while (cin >> s) {
    if (s == "{") {
      markers.push_back(history.size());
    } else if (s == "}") {
      size_t last_size = markers.back();
      markers.pop_back();

      while (history.size() > last_size) {
        pair<string, ll> last_change = history.back();
        vars[last_change.first] = last_change.second;
        history.pop_back();
      }
    } else {
      size_t pos = s.find('=');
      string v1 = s.substr(0, pos);
      string v2 = s.substr(pos + 1);

      history.push_back({v1, vars[v1]});

      if ((v2[0] >= '0' && v2[0] <= '9') || (v2.size() > 1 && v2[0] == '-')) {
        vars[v1] = stoll(v2);
      } else {
        vars[v1] = vars[v2];
        cout << vars[v1] << "\n";
      }
    }
  }
}