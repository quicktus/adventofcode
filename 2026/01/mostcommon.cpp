#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <utility>
#include <algorithm>
#include <iostream>
#include <vector>
#include <list>

// helper lambda function to print key-value pairs
auto print_key_value = [](const auto& key, const auto& value)
{
    std::cout << key << ": " << value << "\n";
};

bool cmp(std::pair<unsigned int, unsigned int> a, std::pair<unsigned int, unsigned int> b){
    return a.first > b.first;
}

int main() {
    std::ifstream file("input.txt");
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string text = buffer.str();

    std::map<std::string, unsigned int> map = {};

    std::stringstream ss(text);
    std::string item;
    while (std::getline(ss, item, '\n')) {
        map[item] = map.contains(item) ? map[item]+1 : 1;
    }

    std::list<std::pair<unsigned int, unsigned int>> l = {};

    for (const auto& [key, value] : map) {
        std::pair<unsigned int, unsigned int> p = {value, std::stoi(key)};
        l.push_back(p);
    }

    l.sort(cmp);
    int i = 0;
    unsigned int res = 1;
    for (std::pair<unsigned int, unsigned int> p : l) {
        if (i == 3) { break; }
        print_key_value(p.first, p.second);
        res *= p.second;
        i++;
    }
    std::cout << "result 1: " << res << "\n\n";

    l.sort();
    i = 0;
    res = 1;
    for (std::pair<unsigned int, unsigned int> p : l) {
        if (i == 3) { break; }
        print_key_value(p.first, p.second);
        res *= p.second;
        i++;
    }
    std::cout << "result 2: " << res << "\n";
}
