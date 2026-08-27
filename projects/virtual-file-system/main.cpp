#include "file_system.hpp"

int main() {
        Directory root("root");
        ifstream theFile("terminal_file.txt");
        if (theFile.is_open()) {
            root.deserialize(theFile, &root);
        }
        Shell myShell(&root);
        myShell.run();
        return 0;
}
