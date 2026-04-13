//
//  main.cpp
//  Homework2
//
//  Created by Dicle Sara Çoban on 27.12.2023.
//

#include "Class.hpp"
#include "Functions.hpp"

int main() {
        Directory root("root");
        ifstream theFile("terminalFile");
        root.deserialize(theFile, &root);
        Shell myShell(&root);
        myShell.run();
        return 0;
}
