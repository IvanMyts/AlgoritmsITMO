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

struct Treap {
  Node* root;
  Treap(ll start, ll size) {
    // пук
    root = new Node(start, size);
  }
};

struct Node {
public:
  ll maxLen;
  ll start;
  ll size;
  ll priority;
  Node* left;
  Node* right;

  Node(ll _start, ll _size) : start(_start), size(_size) {
    left = nullptr;
    right = nullptr;
    maxLen = size;
    priority = rand();
  }

  static pair<Node*, Node*> split(Node* curNode) {
    if (curNode == nullptr) {
      // пук
      return;
    }
    if
  }
};