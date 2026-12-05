#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

int main() {
  int A, B;
  cin >> A >> B;
  if (A * 254 > B * 100) {
    cout << "A" << endl;
  } else {
    cout << "B" << endl;
  }
  return 0;
}
