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

struct Node {
  int maxFreeInterval;
  bool isLeaf, isFree;
  int l, r;
  Node *left, *right;
  Node(int l, int r, bool isFree)
      : l(l), r(r), isLeaf(isLeaf), isFree(isFree) {}
};

int main() {}