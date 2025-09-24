#include "lock.hpp"
#include "unlock.hpp"
#include <iostream>

int main() {
    std::cout << "\033[1;32mWelcome To SLT CLI!\033[0m\n"; // Green color

    int choice;
    std::cout << "Pick One:\n1. Lock a file\n2. Unlock a file\nChoice: ";
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 1) lockFile();
    else if (choice == 2) unlockFile();
    else std::cout << "Invalid choice!\n";

    return 0;
}
