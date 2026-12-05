#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>

unsigned int find_min_segment_size(const std::string &line) {
  for (unsigned int segment_len = 1; segment_len < line.length();
       segment_len++) {
    // idea: split into segments of increasing length until one has no conflicts
    bool conflict = false;
    for (unsigned int segment_idx = 0; segment_idx < segment_len;
         segment_idx++) {
      char c = '?';
      for (unsigned int idx = segment_idx; idx < line.length();
           idx += segment_len) {
        if (line[idx] == '?' || line[idx] == c) {
          continue;
        } else if (c == '?' && line[idx] != c) {
          c = line[idx];
        } else {
          conflict = true;
          break;
        }
      }
      if (conflict) {
        break;
      }
    }
    if (!conflict) {
      return segment_len;
    }
  }
  return line.length();
}

int main() {
  std::ifstream file("input.txt");
  std::ostringstream buffer;
  buffer << file.rdbuf();
  std::string text = buffer.str();

  unsigned int res1 = 0;
  std::stringstream ss(text);
  std::string line;
  while (std::getline(ss, line, '\n')) {
    res1 += find_min_segment_size(line);
  }
  std::cout << "result 1: " << res1 << "\n";

  text.erase(std::remove(text.begin(), text.end(), '\n'), text.end());
  unsigned int res2 = find_min_segment_size(text);
  
  std::cout << "result 2: " << res2 << "\n";
}
