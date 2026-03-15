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

int bin_tree[150000 * 4];
int arr[150000];

void build_tree(int node, int l, int r) {
  if (r - l == 1) {
    bin_tree[node] = arr[l];
    return;
  }
  int mid = (l + r) / 2;
  build_tree(node * 2 + 1, l, mid);
  build_tree(node * 2 + 2, mid, r);
  bin_tree[node] = min(bin_tree[node * 2 + 1], bin_tree[node * 2 + 2]);
}

int get_min(int node, int l, int r, int ql, int qr) {
  if (ql >= r || qr <= l) {
    return 1e9;
  }
  if (ql <= l && qr >= r) {
    return bin_tree[node];
  }
  int mid = (l + r) / 2;
  return min(get_min(node * 2 + 1, l, mid, ql, qr),
             get_min(node * 2 + 2, mid, r, ql, qr));
}

int main() {
  int n, k;
  cin >> n >> k;
  for (int i = 0; i < n; i++) {
    cin >> arr[i];
  }
  build_tree(0, 0, n);
  for (int i = 0; i <= n - k; i++) {
    cout << get_min(0, 0, n, i, i + k) << ' ';
  }
}