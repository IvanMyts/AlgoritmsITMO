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

mt19937 rng(1337);

struct Node {
  ll start;
  ll size;
  ll maxLen;
  ll prior;
  Node *left, *right;
};

const int MAX_NODES = 400005;
Node pool[MAX_NODES];
int pool_sz = 0;

Node* newNode(ll start, ll size) {
  Node* res = &pool[pool_sz++];
  res->start = start;
  res->size = size;
  res->maxLen = size;
  res->prior = rng();
  res->left = res->right = nullptr;
  return res;
}

void update(Node* root) {
  if (!root)
    return;
  root->maxLen = root->size;
  if (root->left)
    root->maxLen = max(root->maxLen, root->left->maxLen);
  if (root->right)
    root->maxLen = max(root->maxLen, root->right->maxLen);
}

pair<Node*, Node*> split(Node* root, ll k) {
  if (!root)
    return {nullptr, nullptr};
  if (root->start > k) {
    auto t = split(root->left, k);
    root->left = t.second;
    update(root);
    return {t.first, root};
  } else {
    auto t = split(root->right, k);
    root->right = t.first;
    update(root);
    return {root, t.second};
  }
}

Node* merge(Node* left, Node* right) {
  if (!left)
    return right;
  if (!right)
    return left;
  if (left->prior > right->prior) {
    left->right = merge(left->right, right);
    update(left);
    return left;
  } else {
    right->left = merge(left, right->left);
    update(right);
    return right;
  }
}

Node* find_leftmost(Node* root, ll k) {
  if (!root || root->maxLen < k)
    return nullptr;
  if (root->left && root->left->maxLen >= k)
    return find_leftmost(root->left, k);
  if (root->size >= k)
    return root;
  return find_leftmost(root->right, k);
}

ll allocate_memory(Node*& root, ll k) {
  Node* target = find_leftmost(root, k);
  if (!target)
    return -1;

  ll alloc_start = target->start;
  ll old_size = target->size;

  auto p1 = split(root, alloc_start - 1);
  auto p2 = split(p1.second, alloc_start);
  root = merge(p1.first, p2.second);

  if (old_size > k) {
    Node* rem = newNode(alloc_start + k, old_size - k);
    auto p3 = split(root, rem->start);
    root = merge(p3.first, merge(rem, p3.second));
  }

  return alloc_start;
}

void free_memory(Node*& root, ll L, ll size) {
  if (size == 0)
    return;

  auto p1 = split(root, L);
  Node* T1 = p1.first;
  Node* T2 = p1.second;

  Node* prev = T1;
  while (prev && prev->right)
    prev = prev->right;

  if (prev && prev->start + prev->size == L) {
    L = prev->start;
    size += prev->size;
    auto p_prev = split(T1, prev->start - 1);
    T1 = p_prev.first;
  }

  Node* next = T2;
  while (next && next->left)
    next = next->left;

  if (next && next->start == L + size) {
    size += next->size;
    auto p_next = split(T2, next->start);
    T2 = p_next.second;
  }

  Node* n_node = newNode(L, size);
  root = merge(T1, merge(n_node, T2));
}

struct Alloc {
  ll start = 0;
  ll size = 0;
  bool alive = false;
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  ll n, m;
  if (!(cin >> n >> m))
    return 0;

  Node* root = newNode(1, n);
  vector<Alloc> allocations(m + 1);

  for (ll i = 1; i <= m; i++) {
    ll val;
    cin >> val;

    if (val < 0) {
      ll id = -val;

      if (id <= 0 || id > m || !allocations[id].alive) {
        continue;
      }

      Alloc alloc = allocations[id];
      allocations[id].alive = false;

      free_memory(root, alloc.start, alloc.size);

    } else {
      ll k = val;
      ll start_pos = allocate_memory(root, k);

      if (start_pos != -1) {
        allocations[i].start = start_pos;
        allocations[i].size = k;
        allocations[i].alive = true;
      }

      cout << start_pos << "\n";
    }
  }

  return 0;
}