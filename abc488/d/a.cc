#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <vector>
using namespace std;

long long comb2(long long N) { return N * (N - 1) / 2; }

struct UnionFind {
  vector<int> parent, _size;
  int _num_unions;
  // UnonFindが範囲の時の左端と右端
  vector<int> _left;
  vector<int> _right;
  // 追加

  UnionFind(int n) : parent(n, -1), _size(n, 1), _num_unions(n) {
    _left.resize(n, 0);
    _right.resize(n, 0);
    for (int i = 0; i < n; i++) {
      _left.at(i) = i;
      _right.at(i) = i;
    }
    // 追加
  }

  int root(int x) {
    if (parent[x] == -1) {
      return x;
    } else {
      //return root(parent[x]);  // O(logN)
      return parent[x] = root(parent[x]);  // O(alpha(N))
    }
  }

  bool issame(int x, int y) {
    return root(x) == root(y);
  }

  bool unite(int x, int y) {
    x = root(x);
    y = root(y);
    if (x == y) {
      return false;
    }
    if (_size[x] < _size[y]) {
      swap(x, y);  // Union by size
    }
    // xが新しい親
    parent[y] = x;
    _size[x] += _size[y];
    _num_unions--;

    // 範囲の更新
    int nleft = min(_left.at(x), _left.at(y));
    _left.at(x) = nleft;
    int nright = max(_right.at(x), _right.at(y));
    _right.at(x) = nright;
    // 追加

    return true;
  }

  int size(int x) {
    return _size[root(x)];
  }

  int num_unions() {  // unionの数(ひとまとまりになっているグループの数)を返す
    return _num_unions;
  }

  int left(int x) {
    return _left[root(x)];
  }

  int right(int x) {
    return _right[root(x)];
  }
};


int main() {
  int N;
  cin >> N;
  vector<vector<int>> h(N);
  vector<vector<int>> graph(N);
  UnionFind uf(N);
  vector<int> P(N);
  for (int u = 0; u < N; u++) {
    cin >> P.at(u);
    P.at(u)--;
    uf.unite(u, P.at(u));
    h.at(u).push_back(P.at(u));
    // graphは逆向きに張る
    graph.at(P.at(u)).push_back(u);
  }
  int M = uf.num_unions();
  // ループを検出する
  vector<bool> seen0(N, false);  // 探索完了フラグ
  auto dfs = [&](auto dfs, int u) -> int {
    if (seen0.at(u)) { // ループ検出
      return u;
    }
    int ans = -1;
    seen0.at(u) = true;  // 訪問済(訪問完了)
    for (int v : h.at(u)) {
      //if (seen0.at(v) >= 0) {  // ループ検出
      // if (seen0.at(v)) {  // ループ検出
      //   return v;
      // }
      int now = dfs(dfs, v);
      if (now >= 0) {
        ans = now;
      }
    }
    return ans;
  };

  // UFのルートがその番号のループが検出されたか
  vector<bool> is_found(N, false);
  vector<int> roots;  // グラフのルート
  map<int, int> mp1;  // UFのルート番号からシリアル番号へのマップ
  int j = 0;
  map<int, int> mp2;  // シリアル番号からUFのルート番号へのマップ
  for (int u = 0; u < N; u++) {
    if (!seen0.at(u)) {
      int now = dfs(dfs, u);
      if (now >= 0) {
        int uf_root = uf.root(now);
        if (is_found.at(uf_root) == false) {
          roots.push_back(now);
          is_found.at(uf_root) = true;
          mp1[uf_root] = j;
          mp2[j] = uf_root;
          j++;
        }
      }
    }
  }
  assert(j == M);
  assert((int)roots.size() == M);

  vector<vector<int>> vs(M);
  for (int u = 0; u < N; u++) {
    int uf_root = uf.root(u);
    int j = mp1[uf_root];
    vs.at(j).push_back(u);
  }

  long long ans = 0;
  vector<int> depth(N, -1);  // 探索完了フラグ dfs用
  vector<bool> visited(N, false);  // 周期用 探索完了フラグ
  vector<bool> seen(N, false);  // 探索完了フラグ
  for (int root: roots) {
    // ループの周期を求める
    int u = root;
    int period = 0;  // 周期
    while (true) {
      if (visited.at(u) == true) {
        break;
      }
      visited.at(u) = true;
      period++;
      u = P.at(u);
    }
    // rootからの距離を求める
    auto dfs = [&](auto dfs, int u, int d) -> void {
      depth.at(u) = d;
      // if () {
      //   return;
      // }
      for (int v : graph.at(u)) {
        if (depth.at(v) >= 0) {
          continue;
        }
        dfs(dfs, v, d + 1);
      }
    };
    dfs(dfs, root, 0);
    // 距離を集計する
    vector<int> count(period, 0);
    int uf_root = uf.root(root);
    int j= mp1[uf_root];
    for (int u : vs.at(j)) {
      count.at(depth.at(u) % period)++;
    }
    // 集計
    long long now = 0;
    for (long long cnt : count) {
      now += comb2(cnt);
    }
    ans += now;
  }
  cout << ans << '\n';
  return 0;
}
