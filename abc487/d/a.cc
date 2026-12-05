#include <algorithm>
#include <cassert>
#include <iostream>
#include <set>
#include <vector>
using namespace std;

int main() {
  int N, M;
  cin >> N >> M;
  vector<int> SX(N), SY(N);
  for (int i = 0; i < N; i++) {
    cin >> SY.at(i) >> SX.at(i);
  }
  vector<int> TX(M), TY(M);
  for (int j = 0; j < M; j++) {
    cin >> TY.at(j) >> TX.at(j);
  }
  vector<pair<int, int>> ans(2);

  // 一番左の一番上を返す
  auto f = [&](vector<int> Y, vector<int> X) -> pair<int, int> {
    int N = Y.size();
    const int INF = 1e9;
    int y0 = INF, x0 = INF;
    for (int i = 0; i < N; i++) {
      if (X.at(i) < x0) {
        x0 = X.at(i);
        y0 = Y.at(i);
      } else if (X.at(i) == x0) {
        if (Y.at(i) < y0) {
          x0 = X.at(i);
          y0 = Y.at(i);
        }
      }
    }
    return make_pair(y0, x0);
  };
  
  // 一番右の一番下を返す
  auto g = [&](vector<int> Y, vector<int> X) -> pair<int, int> {
    int N = Y.size();
    const int INF = 1e9;
    int y0 = -INF, x0 = -INF;
    for (int i = 0; i < N; i++) {
      if (X.at(i) > x0) {
        x0 = X.at(i);
        y0 = Y.at(i);
      } else if (X.at(i) == x0) {
        if (Y.at(i) > y0) {
          x0 = X.at(i);
          y0 = Y.at(i);
        }
      }
    }
    return make_pair(y0, x0);
  };

  auto [y0, x0] = f(SY, SX);
  auto [y1, x1] = g(SY, SX);
  auto [Y0, X0] = f(TY, TX);
  auto [Y1, X1] = g(TY, TX);

  set<pair<int, int>> ss, ts;
  auto h = [&](int dy, int dx) {
    for (int i = 0; i < N; i++) {
      int ny = SY.at(i) + dy;
      int nx = SX.at(i) + dx;
      ss.insert(make_pair(ny, nx));
    }
  };

  {
    int dx = X0 - x0;
    int dy = Y0 - y0;
    h(dy, dx);
    ans.at(0) = make_pair(dy, dx);
  }
  {
    int dx = X1 - x1;
    int dy = Y1 - y1;
    h(dy, dx);
    ans.at(1) = make_pair(dy, dx);
  }

  for (int j = 0; j < M; j++) {
    ts.insert(make_pair(TY.at(j), TX.at(j)));
  }

  if (ss == ts) {
    cout << 2 << endl;
    for (int k = 0; k < 2; k++) {
      cout << ans.at(k).first << ' ' << ans.at(k).second << endl;
    }
  } else {
    cout << -1 << endl;
  }
  return 0;
}
