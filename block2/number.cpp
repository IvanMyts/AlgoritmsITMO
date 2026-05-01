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

bool comp(string& a, string& b) {
  string s1 = a + b;
  string s2 = b + a;
  for (size_t i = 0; i < s1.size(); i++) {
    if (s1[i] > s2[i]) {
      return true;
    } else if (s1[i] < s2[i]) {
      return false;
    }
  }
  return false;
}

int main() {
  string s;
  vector<string> numbers;
  while (cin >> s) {
    numbers.push_back(s);
  }
  sort(numbers.begin(), numbers.end(), comp);
  for (size_t i = 0; i < numbers.size(); i++) {
    cout << numbers[i];
  }
}
