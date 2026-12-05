#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>
using namespace std;

/**
 * Dijkstra's algorithm
 * 計算量：(O|E|log|V|)
 * 使用例：
 *   vector<long long> dist = dijstra(graph, start);
 *   long long ans = *min_element(dist.begin(), dist.end());
 */
// vector<long long> dijkstra(vector<vector<pair<int, long long> > > graph, int start)  {
//   int N = graph.size();
//   vector<long long> dist(N, INF);
//   priority_queue<pair<long long, int>, vector<pair<long long, int> >, greater<pair<long long, int> > > pq;
//   dist.at(start) = 0;
//   pq.push(make_pair(0, start));
//   while (!pq.empty()) {
//     long long distu = pq.top().first;
//     int u = pq.top().second;
//     pq.pop();
//     if (distu > dist.at(u)) {
//       continue;  // Garbage
//     }
//     for (pair<int, long long> p : graph.at(u)) {
//       int v = p.first;
//       long long cost = p.second;
//       if (distu + cost < dist.at(v)) {
//         dist.at(v) = distu + cost;
//         pq.push(make_pair(dist.at(v), v));
//       }
//     }
//   }
//   return dist;
// }

int main() {
  int N;
  cin >> N;
  vector<vector<int>> A(N, vector<int>(N));
  for (int y = 0; y < N; y++) {
    for (int x = 0; x < N; x++) {
      cin >> A.at(y).at(x);
    }
  }
  const int INF = 1e9;
  vector<vector<int>> dist(N, vector<int>(N, INF));
  priority_queue<tuple<int, int, int>, vector<tuple<int, int, int> >, greater<tuple<int, int, int> > > pq;
  dist.at(0).at(0) = 1;
  pq.push(make_tuple(1, 0, 0));
  while (!pq.empty()) {
    auto [distu, y, x] = pq.top();
    pq.pop();
    if (distu > dist.at(y).at(x)) {
      continue;
    }
    const int dy[4] = {0, -1, 0, +1};
    const int dx[4] = {+1, 0, -1, 0};
    for (int k = 0; k < 4; k++) {
      int ny = y + dy[k];
      int nx = x + dx[k];
      if (ny < 0 || ny >= N || nx < 0 || nx >= N) {
        continue;
      }
      if (distu % 2 == 1) { // 今奇数回なので次は下がる方
        if (A.at(y).at(x) <= A.at(ny).at(nx)) {
          continue;
        }
      } else { // 今偶数回なので次は上がる方
        if (A.at(y).at(x) >= A.at(ny).at(nx)) {
          continue;
        }
      }
      int cost = 1;
      if (distu + cost < dist.at(ny).at(nx)) {
        dist.at(ny).at(nx) = distu + cost;
        pq.push(make_tuple(dist.at(ny).at(nx), ny, nx));
      }
    }
  }
  int ans = dist.at(N - 1).at(N - 1);
  if (ans == INF) {
    ans = -1;
  }
  cout << ans << '\n';
  return 0;
}
