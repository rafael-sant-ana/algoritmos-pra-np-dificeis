#include <iostream>
#include <vector>

using namespace std;

bool subsetsum(int t, vector<int> el) {
  if (t == 0) {
    return true;
  } else if (t < 0 || el.empty()) {
    return false;
  }

  int first = el[0];
  el.erase(el.begin());

  return subsetsum(t - first, el) || subsetsum(t, el);
  // primeiro : first petence. segundo : first n pertence.
}

int main() {

  cout << "target sum: ";
  int t; cin >> t;
  
  cout << "number of elements: ";
  int n; cin >> n;
  vector<int> elements(n);

  cout << "now write the elements" << endl;
  for (int i = 0; i < n; i++) {
    cin >> elements[i];
  }

  bool possible = subsetsum(t, elements);

  cout << (possible ? "possible" : "impossible") << endl;
}
