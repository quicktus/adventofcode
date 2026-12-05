#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

int main() {
    std::ifstream file("input.txt");
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string text = buffer.str();

    unsigned int res1, res2, pos_x, pos_y;
    res1 = res2 = pos_x = pos_y = 0;

    unsigned int abs = 0;

    for (char c : text) {
        // check for squares
        if (c == '#') {
            for (int len = 1; (len < 141 - pos_x) && (len < 141 - pos_y); len++) {
                unsigned int pos_abs = pos_x + pos_y * 142;
                if (
                    text[pos_abs + len] == '#' &&           // top right
                    text[pos_abs + len * 142] == '#' &&     // bottom left
                    text[pos_abs + len + len * 142] == '#'  // bottom right
                ) {
                    res1++;
                }
                for (int rot = 1; (rot < 141 - pos_y) && (rot <= pos_x) && (pos_y + rot + len < 141); rot++) {
                    if (
                        text[pos_abs + len + rot * 142] == '#' &&                   // top right
                        text[pos_abs + len * 142 - rot] == '#' &&                   // bottom left
                        text[(pos_abs + len + len * 142 + rot * 142) - rot] == '#'  // bottom right
                    ) {
                        res2++;
                    }
                }
            }
        }

        // track position
        abs++;
        pos_x = (pos_x + 1) % 142;
        if (!pos_x) { pos_y++; } 
    }
    res2 += res1;
    std::cout << "result 1: " << res1 << "\n";
    std::cout << "result 2: " << res2 << "\n";
}
