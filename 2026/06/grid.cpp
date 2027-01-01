#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <list>
#include <map>
#include <cmath>

using namespace std;

class Node {
  public:
    int id;
    list<Node*> next;
    Node(int id) {
        this->id = id;
        next = {};
    }
    bool isEdge() {
      return this->next.size() <= 3;
    }
    bool isCorner() {
      return this->next.size() == 2;
    }
};

Node *retreive_or_create(int id, list<Node *> &nodes) {
  auto target = ranges::find_if(nodes.begin(), nodes.end(), [id](Node *candidate) { return candidate->id == id; });
  if (target != nodes.end()) {
    return *target;
  }

  Node *nodeNew = new Node(id);
  nodes.push_back(nodeNew);

  return nodeNew;
}

void connect(int id1, int id2, list<Node *> &nodes) {
    Node *node1 = retreive_or_create(id1, nodes);
    Node *node2 = retreive_or_create(id2, nodes);
    node1->next.push_back(node2);
    node2->next.push_back(node1);
}

void fill(map<pair<int, int>, Node*> &grid, pair<int, int> coords, list<Node *> &nodes) {
  if (grid.contains(coords)) return;
  if (!grid.contains({coords.first - 1, coords.second})) return;
  if (!grid.contains({coords.first, coords.second - 1})) return;
  if (!grid.contains({coords.first - 1, coords.second - 1})) return;

  Node *nodeW = grid[{coords.first - 1, coords.second}];
  Node *nodeN = grid[{coords.first, coords.second - 1}];
  Node *nodeNW = grid[{coords.first - 1, coords.second - 1}];

  // find node that is in N and W's neighbors but isn't NW and set it at coords.
  Node *current;
  for (auto a : nodeW->next) {
    for (auto b : nodeN->next) {
      if (a->id != b->id) {continue;}
      if (a->id == nodeNW->id) {continue;}
      grid[coords] = a;
      fill(grid, {coords.first + 1, coords.second}, nodes);
      fill(grid, {coords.first, coords.second + 1}, nodes);

      // if (a->id == 2026){
      //   cout << "2026 @ " << coords.first << "," << coords.second << "\n";
      // }
      //if (a->id <= 3){
      //   cout << a->id <<"    @ " << coords.first << "," << coords.second << "\n";
      // }

      return;
    }
  }
}

int main() {
  ifstream file("input.txt");
  ostringstream buffer;
  buffer << file.rdbuf();
  string text = buffer.str();

  list<Node *> nodes = {};
  size_t start = 0;
  size_t posbr;

  while ((posbr = text.find("\n", start)) != string::npos) {
    size_t posmin = text.find("-", start);
    int id = stoi(text.substr(start, posmin - start));
    Node *n = retreive_or_create(id, nodes);
    start = posmin + 1;
    {
      while (true) {
        size_t targetend = text.find(",", start);
        if (targetend > posbr) {
          targetend = posbr;
        }
        int targetid = stoi(text.substr(start, posmin - start));
        connect(id, targetid, nodes);
        start = targetend + 1;
        if (targetend == posbr) {
          break;
        }
      }
    }
    start = posbr + 1;
  }

  // for (auto n : nodes) std::cout << n->id << ' ';

  map<std::pair<int, int>, Node*> grid = {};

  // find a corner node to start on
  Node *corner = *ranges::find_if(nodes.begin(), nodes.end(), [](Node *candidate) { return candidate->isCorner(); });
  grid[{0, 0}] = corner;
  grid[{0, 1}] = corner->next.back();
  grid[{1, 0}] = corner->next.front();

  // fill up the edges
  Node *current = grid[{0, 1}];
  Node *prev = grid[{0, 0}];
  int idx_y = 1;
  while (true) {
    auto nodeNeighbor = ranges::find_if(current->next.begin(), current->next.end(), [current, prev](Node *candidate) { return candidate->isEdge() && candidate->id != prev->id; });
    if (nodeNeighbor == current->next.end()) {break;}
    grid[{0, ++idx_y}] = *nodeNeighbor;
    if ((*nodeNeighbor)->isCorner()) {break;}
    prev = current;
    current = *nodeNeighbor;
  }
  current = grid[{1, 0}];
  prev = grid[{0, 0}];
  int idx_x = 1;
  while (true) {
    auto nodeNeighbor = ranges::find_if(current->next.begin(), current->next.end(), [current, prev](Node *candidate) { return candidate->isEdge() && candidate->id != prev->id; });
    if (nodeNeighbor == current->next.end()) {break;}
    grid[{++idx_x, 0}] = *nodeNeighbor;
    if ((*nodeNeighbor)->isCorner()) {break;}
    prev = current;
    current = *nodeNeighbor;
  }

  fill(grid, {1, 1}, nodes);

  cout << "result 1: " << grid[{idx_x / 2, idx_y / 2}]->id << "\n";

  pair<int, int> true_1 = {47, 30};
  pair<int, int> true_2 = {29, 59};
  pair<int, int> true_3 = {56, 35};
  pair<int, int> guessed_1;
  pair<int, int> guessed_2;
  pair<int, int> guessed_3;
  pair<int, int> guessed_2026;

  for (int x = 0; x <= idx_x; x++) {
    for (int y = 0; y <= idx_y; y++) {
      if (grid[{x, y}]->id == 1) {
          guessed_1 = {x, y};
      }
      if (grid[{x, y}]->id == 2) {
          guessed_2 = {x, y};
      }
      if (grid[{x, y}]->id == 3) {
          guessed_3 = {x, y};
      }
      if (grid[{x, y}]->id == 2026) {
          guessed_2026 = {x, y};
      }
    }
  }

  pair<int, int> u = {guessed_2.first - guessed_1.first, guessed_2.second - guessed_1.second};  // 1->2
  pair<int, int> v = {guessed_3.first - guessed_1.first, guessed_3.second - guessed_1.second};  // 1->3
  pair<int, int> w = {guessed_2026.first - guessed_1.first, guessed_2026.second - guessed_1.second};  // 1->2026

  double det = u.first * v.second - u.second * v.first;
  double alpha = (w.first * v.second - w.second * v.first) / det;
  double beta  = (u.first * w.second - u.second * w.first) / det;

  pair<int, int> tu = {true_2.first - true_1.first, true_2.second - true_1.second};
  pair<int, int> tv = {true_3.first - true_1.first, true_3.second - true_1.second};

  int tx = round(true_1.first  + alpha * tu.first  + beta * tv.first);
  int ty = round(true_1.second + alpha * tu.second + beta * tv.second);

  cout << "result 2: " << tx << "," << ty << "\n";
}
