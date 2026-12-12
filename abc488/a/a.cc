#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

int main() {
  string S, T, U;
  cin >> S >> T >> U;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      string now;
      now.push_back(S.at(i));
      now.push_back(T.at(j));
      if (now == U) {
        cout << "Yes" << endl;
        return 0;
      }
    }
  }
  cout << "No" << '\n';
  return 0;
}
