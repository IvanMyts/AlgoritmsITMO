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

map<char, ll> amount;
map<char, ll> weight;

bool comp(char& a, char& b) {
  return weight[a] > weight[b];
  // костыль
}

int main() {
  string s;
  cin >> s;
  for (size_t i = 0; i < s.size(); i++) {
    amount[s[i]]++;
  }
  for (char c = 'a'; c <= 'z'; c++) {
    cin >> weight[c];
  }
  sort(s.begin(), s.end(), comp);
  string result(s.size(), ' ');
  ll l = 0;
  ll r = s.size() - 1;
  map<char, bool> used;
  for (size_t i = 0; i < s.size(); i++) {
    if (amount[s[i]] >= 2 && !used[s[i]]) {
      result[l] = s[i];
      result[r] = s[i];
      l++;
      r--;
      amount[s[i]] -= 2;
      used[s[i]] = true;
      i++;
    }
  }
  for (size_t i = 0; i < s.size(); i++) {
    if (amount[s[i]] > 0) {
      result[l] = s[i];
      amount[s[i]]--;
      l++;
    }
  }
  cout << result << endl;
}