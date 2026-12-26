#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <list>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

enum Ops {
  APP,
  MUL,
  DIV,
  REP,
  OCT,
  REM,
};

struct button { enum Ops op; int param0; int param1;};

size_t exec(size_t current, button button) {
  size_t next = 0;
  switch (button.op) {
    case APP:
      next = current * 10 + button.param0;
      break;
    case MUL:
      next = current * button.param0;
      break;
    case DIV:
      next = current / button.param0;
      break;
    case REP:
      {
        if (current == 0 && button.param0 == 0) {return button.param1;}  // edge case for 0
        for (int i = 0; current != 0; i++) {
          int digit = current % 10;
          if (digit == button.param0) {
            digit = button.param1;
          }
          next += digit * pow(10, i);
          current /= 10;
        }
        break;
      }
    case OCT:
      {
        for (int i = 0; current > 0; i++) {
          int digit = current % 8;
          next += digit * pow(10, i);
          current /= 8;
        }
        break;
      }
    case REM:
      next = current / 10;
  }
  return next <= 9999 ? next : current;
}

list<size_t> try_all(size_t current, list<button> buttons, list<size_t> top, int depth) {
  // for (auto t : top) cout << t << " ";
  // cout << "\n";

  if (depth == 0) {return top;}
  for (button b : buttons) {
    size_t next = exec(current, b);
    bool unique = find(top.begin(), top.end(), next) == top.end();
    if (unique) {
      auto it = lower_bound(top.begin(), top.end(), next);
      top.insert(it, next);
    }
    if (unique || depth > 0) {
      top = try_all(next, buttons, top, depth - 1);
    }
  }
  return top;
}

vector<string> split(string s, char delim_start, char delim_end) {
    size_t pos_start = 0;
    vector<string> res;

    while ((pos_start = s.find(delim_start, pos_start)) != string::npos) {
      size_t pos_end = s.find(delim_end, pos_start);
      if (pos_end == string::npos) {break;}
      string token = s.substr(pos_start+1, (pos_end-pos_start)-1);
      pos_start = pos_end;
      res.push_back(token);

    }
    return res;
}

int main() {
  ifstream file("input.txt");
  ostringstream buffer;
  buffer << file.rdbuf();
  string text = buffer.str();

  char LPAREN = '[';
  char RPAREN = ']';
  char ASTERISK = '*';
  char SLASH = '/';
  string ARROW = "->";
  string OCT = "oct";
  string BKSP = "bksp";


  size_t res1, res2;
  res1 = res2 = 0;
  button b;

  vector<string> v = split (text, LPAREN, RPAREN);

  list<button> buttons = {};
  for (string s : v) {
    button b = {};
    if (s[0] == ASTERISK) {
      b.op = Ops::MUL;
      b.param0 = stoi(s.substr(1, s.length()-1));
    }
    else if (s[0] == SLASH) {
      b.op = Ops::DIV;
      b.param0 = stoi(s.substr(1, s.length()-1));
    }
    else if (s.compare(BKSP) == 0) {
      b.op = Ops::REM;
    }
    else if (s.compare(OCT) == 0) {
      b.op = Ops::OCT;
    }
    else if (s.find(ARROW) != string::npos) {
      int pos_arrowhead = s.find(ARROW)+2;
      b.op = Ops::REP;
      b.param0 = stoi(s);
      b.param1 = stoi(s.substr(pos_arrowhead, s.length() - pos_arrowhead));
    }
    else {
      b.op = Ops::APP;
      b.param0 = stoi(s);
    }
    buttons.push_back(b);
  }

  list<size_t> top = try_all(0, buttons, {0}, 3);
  for (auto n : top) {res1 +=n;}
  cout << "result 1: " << res1 << "\n";

  top = try_all(0, buttons, {0}, -1);
  for (auto n : top) {res2 +=n;}
  cout << "result 2: " << res2 << "\n";
}
