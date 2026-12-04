#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

int main() {
    std::ifstream file("input.txt");
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string text = buffer.str();

    // roygbv
    // 012345

    unsigned int res1 = 0;
    unsigned int res2 = 0;
    for (char c : text) {
        int cur = res1 % 6;
        int next;

        switch(c) {
        case 'r':
            next = 0; 
            break;
        case 'o':
            next = 1;
            break;
        case 'y':
            next = 2;
            break;
        case 'g':
            next = 3;
            break;
        case 'b':
            next = 4;
            break;
        case 'v':
            next = 5;
            break;
        default:
            return -1;
        }

        if (next <= cur) {next += 6;}
        res1 += next - cur;
        res2 += 6;
    }
    res2 -= 5;  // assumes every color comes up at least once
    std::cout << "result 1: " << res1 << "\n";
    std::cout << "result 2: " << res2 << "\n";
}
