#include "Class.hpp"

int main() {
        Directory root("root");
        ifstream theFile("/Users/diclesaracoban/Desktop/DicleOS/DicleOS/terminalFile.txt");
        root.deserialize(theFile, &root);
        Shell myShell(&root);
        myShell.run();
        return 0;
}
