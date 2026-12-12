#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

int main() {
  string S;
  cin >> S;
  vector<int> count(26, 0);
  for (char c : S) {
    count.at(c - 'a')++;
  }
  string ans;
  for (int i = 0; i < 26; i++) {
    if (count.at(i) > 0) {
      ans.push_back('a' + i);
    }
  }
  cout << ans << '\n';
  return 0;
}
