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

struct Pos {
  int x, y;
  int dist;
  Pos() : x(0), y(0), dist(0) {
    // ./Solution.cpp:22:63: error: code should be clang-formatted
    // [-Wclang-format-violations]
  }
  Pos(int _x, int _y, int _dist) : x(_x), y(_y), dist(_dist) {
    // ./Solution.cpp:22:63: error: code should be clang-formatted
    // [-Wclang-format-violations]
  }
  bool operator<(Pos const& other) const {
    // пук
    return dist > other.dist;
  }
};

char land[1001][1001];
char history[1001][1001];
priority_queue<Pos> pq;

int main() {
  for (int i = 0; i < 1001; i++) {
    for (int k = 0; k < 1001; k++) {
      history[i][k] = '.';
    }
  }
  vector<char> ans;
  int n, m, xStart, yStart, xFin, yFin;
  cin >> n >> m >> xStart >> yStart >> xFin >> yFin;
  xStart--;
  yStart--;
  xFin--;
  yFin--;
  for (int i = 0; i < n; i++) {
    for (int k = 0; k < m; k++) {
      cin >> land[i][k];
    }
  }

  pq.push(Pos(xStart, yStart, 0));
  Pos cur;
  while (!pq.empty()) {
    cur = pq.top();
    pq.pop();
    if (cur.x == xFin && cur.y == yFin) {
      cout << cur.dist << '\n';
      while (cur.x != xStart || cur.y != yStart) {
        ans.push_back(history[cur.x][cur.y]);

        char h = history[cur.x][cur.y];
        if (h == 'N') {
          cur.x += 1;
        } else if (h == 'S') {
          cur.x -= 1;
        } else if (h == 'W') {
          cur.y += 1;
        } else if (h == 'E') {
          cur.y -= 1;
        } else {
          return 0;
        }
      }
      for (int i = (int)ans.size() - 1; i >= 0; --i) {
        cout << ans[i];
      }
      return 0;
    }
    Pos offset = cur;
    offset.x--;
    if (offset.x >= 0 && history[offset.x][offset.y] == '.' &&
        land[offset.x][offset.y] != '#') {
      if (land[offset.x][offset.y] == '.') {
        offset.dist = cur.dist + 1;
      } else {
        offset.dist = cur.dist + 2;
      }
      history[offset.x][offset.y] = 'N';
      pq.push(offset);
    }

    offset = cur;
    offset.x++;
    if (offset.x < n && history[offset.x][offset.y] == '.' &&
        land[offset.x][offset.y] != '#') {
      if (land[offset.x][offset.y] == '.') {
        offset.dist = cur.dist + 1;
      } else {
        offset.dist = cur.dist + 2;
      }
      history[offset.x][offset.y] = 'S';
      pq.push(offset);
    }

    offset = cur;
    offset.y--;
    if (offset.y >= 0 && history[offset.x][offset.y] == '.' &&
        land[offset.x][offset.y] != '#') {
      if (land[offset.x][offset.y] == '.') {
        offset.dist = cur.dist + 1;
      } else {
        offset.dist = cur.dist + 2;
      }
      history[offset.x][offset.y] = 'W';
      pq.push(offset);
    }

    offset = cur;
    offset.y++;
    if (offset.y < m && history[offset.x][offset.y] == '.' &&
        land[offset.x][offset.y] != '#') {
      if (land[offset.x][offset.y] == '.') {
        offset.dist = cur.dist + 1;
      } else {
        offset.dist = cur.dist + 2;
      }
      history[offset.x][offset.y] = 'E';
      pq.push(offset);
    }
  }
  cout << -1;
}
