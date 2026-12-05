#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

int main() {
  int A, B;
  cin >> A >> B;
  if (2 * A <= B) {
    cout << -1 << endl;
    return 0;
  }
  long double x = (long double)2 * A / (2 * A - B);
  long double y = log(x) / log((long double)2);
  long long ans = ceil(y);
  cout << ans << '\n';
  return 0;
}
