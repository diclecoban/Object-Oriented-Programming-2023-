//
//  temp.cpp
//  Homework2
//
//  Created by Dicle Sara Çoban on 4.01.2024.
//

#include "temp.hpp"



void RegularFile::cp(const string& source, const string& newFileName) {
    // Parse the source path to extract directory and file name
    std::istringstream iss(source);
    std::vector<std::string> pathComponents;
    std::string component;

    while (std::getline(iss, component, '/')) {
        if (!component.empty()) {
            pathComponents.push_back(component);
        }
    }

    // Traverse the simulated directory structure to find the source file
    Directory* currentDirectory = currentDir;
    for (size_t i = 0; i < pathComponents.size() - 1; ++i) {
        currentDirectory = currentDirectory->getDirectory(pathComponents[i]);

        if (currentDirectory == nullptr) {
            cout << "Error: Unable to find directory '" << pathComponents[i] << "'." << endl;
            return;
        }
    }

    // Now, currentDirectory is the directory containing the source file
    RegularFile* sourceFile = currentDirectory->getRegularFile(pathComponents.back());

    if (sourceFile == nullptr) {
        cout << "Error: Unable to find file '" << pathComponents.back() << "'." << endl;
        return;
    }

    // Copy the content of the source file to the destination file
    ofstream destFile(newFileName, ios::binary);

    if (!destFile.is_open()) {
        cout << "Error: Unable to open file for copying." << endl;
        return;
    }

    destFile << sourceFile->getContent();

    destFile.close();

    // Add the copied file to the current directory
    currentDir->addDirectory(new RegularFile(newFileName));
}


void deserialize(ifstream inFile) {
    string line;
    while (getline(inFile, line)) {
        size_t pos = line.find(" ");
        if (pos != string::npos) {
            string itemType = line.substr(0, pos);
            string itemName = line.substr(pos + 1);

            if (itemType == "Directory:") {
                Directory* newDir = new Directory(itemName);
                newDir->deserialize(std::move(inFile));  // Pass the ifstream by moving ownership
                content.push_back(newDir);
            } else if (itemType == "RegularFile:") {
                RegularFile* newRegularFile = new RegularFile(itemName);
                content.push_back(newRegularFile);
            } else if (itemType == "LinkedFile:") {
                getline(inFile, line);  // Read the next line for the link target
                string linkTarget = line.substr(0, line.find(" "));
                LinkedFile* newLinkedFile = new LinkedFile(itemName, linkTarget);
                content.push_back(newLinkedFile);
            }
        }
    }
}
