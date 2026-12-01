#include <iostream>

int main() {
    const int values[] = {10, 103, 304, 3040};
    for (const auto value : values) {
        std::cout << value << '\n';
    }
    return 0;
}
