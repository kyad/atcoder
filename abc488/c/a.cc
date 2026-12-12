#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

int main() {
  int N;
  cin >> N;
  string S;
  cin >> S;
  S.insert(S.begin(), '_');
  int A = 0; // 1の個数
  vector<int> B(N + 1, 0); // 0の個数
  for (int i = 1; i <= N; i++) {
    if (S.at(i) == '0') {
      B.at(i)++;
    } else {
      A++;
    }
  }
  for (int i = 1; i <= N; i++) {
    B.at(i) += B.at(i - 1);
  }
  int ans = N + 1;
  for (int l = 1; l <= N - A + 1; l++) {
    int r = l + A - 1;
    int now = B.at(r) - B.at(l - 1);
    ans = min(ans, now);
  }
  cout << ans << '\n';
  return 0;
}
