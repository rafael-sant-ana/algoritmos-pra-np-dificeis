#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <numeric>

using namespace std;

int n, max_w;
vector<int> weights, values;

double get_bound(int level, int weight, int profit) {
  if (weight >= max_w) return 0;

  double bound = profit;
  int total_w = weight;
  
  for (int i = level; i < n; i++) {
    if (total_w + weights[i] <= max_w) {
      total_w += weights[i];
      bound += values[i];
    } else {
      bound += (double)values[i] * (max_w - total_w) / weights[i];
      break;
    }
  }

  return bound;
}

struct Node {
  int level;
  int profit;
  int weight;
  double bound;
};

struct Cmp {
  bool operator()(const Node& a, const Node& b) {
    return a.bound < b.bound;
  }
};

int bnb_kps() {
  priority_queue<Node, vector<Node>, Cmp> pq;

  Node root;
  root.level = 0;
  root.weight = 0;
  root.profit = 0;
  root.bound = get_bound(0, 0, 0);

  pq.push(root);

  int best = 0;

  while (!pq.empty()) {
    Node u = pq.top();
    pq.pop();

    if (u.bound <= best || u.level == n) continue;

    Node v; // incluindo o elemento
    v.level = u.level + 1;
    v.weight = u.weight + weights[u.level];
    v.profit = u.profit + values[u.level];

    if (v.weight <= max_w && v.profit > best)
      best = v.profit;

    v.bound = get_bound(v.level, v.weight, v.profit);
    if (v.bound > best)
      pq.push(v);


    Node w; // sem incluir o elemento
    w.level = u.level + 1;
    w.weight = u.weight;
    w.profit = u.profit;
    w.bound = get_bound(w.level, w.weight, w.profit);

    if (w.bound > best)
      pq.push(w);
  }

  return best;
}

int main() {
  cout << "number of elements: ";
  cin >> n;
  cout << "max weight: ";
  cin >> max_w;
  
  cout << "now the weights of the items" << endl;
  weights.resize(n);

  for (int i = 0; i < n; i++) {
    cin >> weights[i];
  }

  cout << "now the value of the items" << endl;

  values.resize(n);
  for (int i = 0; i < n; i++) {
    cin >> values[i];
  }

  vector<int> idx(n);
  iota(idx.begin(), idx.end(), 0);
  sort(idx.begin(), idx.end(), [&](int a, int b) {
    return (double)values[a]/weights[a] > (double)values[b]/weights[b];
  });

  vector<int> w2(n), v2(n);
  for (int i = 0; i < n; i++) {
    w2[i] = weights[idx[i]];
    v2[i] = values[idx[i]];
  }
  weights = w2;
  values = v2;

  int max_value = bnb_kps();

  cout << max_value << endl;

  return 0;
}
