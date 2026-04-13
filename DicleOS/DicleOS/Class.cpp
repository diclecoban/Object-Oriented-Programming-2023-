//
//  Class.cpp
//  DicleOS
//
//  Created by Dicle Sara Çoban on 12.01.2024.
//

#include "Class.hpp"

void RegularFile::cat(const string& fileName){
    for(auto file: contentFile)
    {
        cout << file;
    }
    cout << endl;
}

void RegularFile::serialize(ofstream& outFile) const {
    // Write file type, name, and size to the output file
    outFile << getType() << endl;
    outFile << getName() << endl;
    outFile << getSize() << endl;

    // Open the file content in binary mode
    ifstream fileContent(name, std::ios::binary);

    // Check if the file is open
  /*  if (!fileContent.is_open()) {
        cerr << "Regular File serialize error." << endl;
        return;
    } */

    // Write the binary content of the file to the output file
    outFile << fileContent.rdbuf();

    // Close the file content stream
    fileContent.close();
}

void LinkedFile::serialize(ofstream& outFile) const {
    // Write file type, name, and size to the output file
    outFile << getType() << endl;
    outFile << getName() << endl;
    outFile << getSize() << endl;

    // Write the linked file content to the output file
    ifstream fileContent(name);

    // Check if the file is open
    if (!fileContent.is_open()) {
        cerr << "Linked file serialize error." << endl;
        return;
    }

    // Write the binary content of the file to the output file
    outFile << fileContent.rdbuf();

    // Close the file content stream
    fileContent.close();
}

void Directory::serialize(ofstream& outFile) const {
    // If the directory has a parent, write type, name, and size to the output file
    if (parentDir != nullptr) {
        outFile << getType() << endl;
        outFile << getName() << endl;
        outFile << content.size() << endl;
    }

    // Write the serialization of each file or directory in the content vector
    for (auto& file : content) {
        file->serialize(outFile);
        outFile << endl;
    }
}

void RegularFile::copyContent(istream& source, ostream& destination) {
    char character;
    while (source.get(character)) {
        contentFile.push_back(character);
        destination << character;
    }
    
    setSize(contentFile.size());
    
}

 void Directory::cp(const string& source, const string& newFileName){
        ifstream sourceFile(source, ios::binary);
        ofstream destFile(newFileName, ios::binary);

    if (!sourceFile.is_open()) {
        cerr << "Error: Unable to open source file '" << source << "' for copying." << endl;
        return;
    }

    if (!destFile.is_open()) {
        cerr << "Error: Unable to open destination file '" << newFileName << "' for copying." << endl;
        sourceFile.close();
        return;
    }
         RegularFile* newFile = new RegularFile(newFileName,parentDir);
         newFile->copyContent(sourceFile, destFile);
         content.push_back(newFile);
    
    sourceFile.close();
    destFile.close();
}

void LinkedFile::cat(const string& fileName){
    //it reads without closing the execution.
        if(auto* file = dynamic_cast<RegularFile*>(fileobj))
        {
            file->cat(fileName);
        }
}

void Directory::cd(Directory*& currentDir, const string& targetDirName) {
    
    if(targetDirName.empty())
    {
        while (currentDir->parentDir != nullptr) {
            currentDir = currentDir->parentDir;
        }
        return;
    }
    if (targetDirName == "..") {
        // Move to the parent directory
        if (currentDir->parentDir != nullptr) {
            currentDir = currentDir->parentDir;
        } else {
            cout << "Error: Already in the root directory." << endl;
        }
    } else {
        // Move to a child directory
        for (const auto& file : currentDir->content) {
            if (file->getName() == targetDirName && file->getType() == "Directory") {
                currentDir = dynamic_cast<Directory*>(file);
                return;
            }
        }
        
        cout << "Error: Directory not found." << endl;
    }
}

void Directory::rm(const string& name){
    vector<File*> temp;
    for (auto* it : content) {
        if (it->getType() == "Directory" && it->getName() == name) {
            Directory* dir = dynamic_cast<Directory*>(it);
            if (!dir->getContent().empty()) {
                cout << "The directory is not empty" << endl;
            } else {
                delete it;  // Delete the directory object
                continue;   // Skip adding it to temp
            }
        }
        if (it->getType() == "RegularFile" && it->getName() == name) {
            delete it;  // Delete the directory object
            continue;   // Skip adding it to temp
        }
        if (it->getType() == "LinkedFile" && it->getName() == name) {
            delete it;  // Delete the directory object
            continue;   // Skip adding it to temp
        }
        temp.push_back(it);
    }
    content.swap(temp);
    
    saveDirectoryStructure();
}

void Directory::saveDirectoryStructure() const {
    ofstream outFile("/Users/diclesaracoban/Desktop/DicleOS/DicleOS/terminalFile.txt");
    if (!outFile.is_open()) {
        cerr << "Save directory error.\n";
        return;
    }

    serialize(outFile);
    
    outFile.close();
}

void Directory::mkdir(Directory* currentDir, const string& newDirName) {
    Directory* newDirectory = new Directory(newDirName);
    newDirectory->parentDir = currentDir;
    currentDir->addDirectory(newDirectory);
}

void Directory::ls(int indentation) const {

    for (const auto& file : content) {
        if (file->getType() == "Directory") {
            cout << string((indentation + 1), ' ') << "D " << file->getCreationTime() << " " << file->getName() << endl;
        }
        else if(file->getType() == "RegularFile") {
            cout << string(indentation,' ') << "F " <<file->getName() << " " << file->getCreationTime() << " " << file->getSize() << " Bytes" << endl;
        }
        else if(file->getType() == "LinkedFile") {
            cout << string(indentation,' ') << "F-> " <<file->getName() << " " << file->getCreationTime() << " " << file->getSize() << " Bytes" << endl;
        }
    }
}

void Directory::cat(const string& fileName){
    for (const auto& file : content) {
        if (file->getName() == fileName && file->getType() != "Directory") {
            file->cat(fileName);
            return;
        }
    }
}

void Directory::lsRecursive(int indentation) const {
    cout << string(indentation, ' ') << "D " << getName() << endl;

    for (const auto& file : content) {
        if (file->getType() == "Directory") {
            dynamic_cast<const Directory*>(file)->lsRecursive(indentation + 1);
        } else if(file->getType() == "RegularFile") {
            cout << string((indentation), ' ') << "F " << file->getName() << " " << " " << file->getCreationTime() << " " << file->getSize() << " Bytes" << endl;
        } else if(file->getType() == "LinkedFile") {
            cout << string((indentation), ' ') << "F-> " << file->getName() << " " << " " << file->getCreationTime() << " " << file->getSize() << " Bytes" << endl;
        }
    }
}

void Directory::link(const string& source, const string& destination) {
    // Check if the source starts with "$" and has "/" in the second position
    if (source.size() >= 2 && source[0] == '$' && source[1] == '/') {
        vector<string> sourceDirs;
        stringstream ss(source.substr(1));
        string dir;
        while (getline(ss, dir, '/')) {
            sourceDirs.push_back(dir);
        }
        
        // You should start with $/root/... it works in the same directory

        RegularFile* regularLink = nullptr;
        for (auto* file : content) {
            if (file->getName() == sourceDirs.back() && file->getType() == "RegularFile") {
                regularLink = dynamic_cast<RegularFile*>(file);
                break;
            }
        }

        if (regularLink) {
            LinkedFile* newLinkedFile = new LinkedFile(destination, regularLink);
            content.push_back(newLinkedFile);
        } else {
            cerr << "There isn't any Regular File!" << endl;
        }
    } else {
        cerr << "Invalid source format! Source should start with \"$\" and have \"/\" in the second position." << endl;
    }
}

void Directory::deserialize(ifstream& inFile, Directory* parentDir = nullptr) {
    if (!inFile.is_open()) {
        cerr << "Deserialize error." << endl;
        return;
    }
    string type,name,size;
    while(getline(inFile,type)) {
     if(type == "Directory") {
            getline(inFile,name);
            Directory* newDir = new Directory(name);
            if (parentDir != nullptr) {
                newDir->parentDir = parentDir;
                parentDir->addDirectory(newDir);
            } else {
                parentDir->getName() = newDir->getName();
            }
            newDir->deserialize(inFile, newDir);
    } else if(type == "RegularFile") {
            getline(inFile,name);
            RegularFile* newRegularFile = new RegularFile(name,parentDir);
            size_t newSize;
            inFile >> newSize;
            inFile.ignore();
            newRegularFile->setSize(newSize);
            vector<char> fileContent;
            fileContent.resize(newSize);
            inFile.read(fileContent.data(),newSize);
            newRegularFile->setContent(fileContent);
            content.push_back(newRegularFile);
    } else if(type == "LinkedFile") {
        getline(inFile,name);
        vector<char> fileContent;
        LinkedFile* newLinkedFile = new LinkedFile(name,fileobj);
        newLinkedFile->setContent(fileContent);
        content.push_back(newLinkedFile);
    }
  }
}

void Shell::run(){
    while (true) {
        cout << currentDir->getName() << ">> ";
         getline(cin, command);
        
        if (command == "ls"){
            currentDir->ls(0);
        } else if (command.substr(0, 2) == "cd") {
            string targetDirName = command.substr(3);
            currentDir->cd(currentDir, targetDirName);
        } else if (command.substr(0,3) == "cat") {
            string targetFileName = command.substr(4);
            currentDir->cat(targetFileName);
        } else if (command.substr(0,2) == "cp") {
            vector<string> tokens;
                        stringstream ss(command);
                        string token;
                        while (ss >> token) {
                            tokens.push_back(token);
                        }
            if (tokens.size() == 3) {
                string sourcePath = tokens[1];
                string destinationPath = tokens[2];
                currentDir->cp(sourcePath, destinationPath);}
        } else if (command.substr(0,4) == "link") {
            vector<string> tokens;
            stringstream ss(command);
            string token;
            while (ss >> token) {
                tokens.push_back(token);
            }

            if (tokens.size() == 3 && tokens[0] == "link") {
                string sourcePath = tokens[1];
                string destinationPath = tokens[2];
                currentDir->link(sourcePath, destinationPath);
            }
        } else if (command == "ls -R") {
            currentDir->lsRecursive(0);
        } else if (command.substr(0, 5) == "mkdir") {
            string dirName = command.substr(6);
            currentDir->mkdir(currentDir, dirName);
        } else if (command.substr(0,2) == "rm") {
            string targetName = command.substr(3);
            currentDir->rm(targetName);
        } else if(command == "exit") {
            cout << "Exitting..." << endl;
            currentDir->saveDirectoryStructure();
            exit(1);
        } else
            cout << "Wrong command line. Please try again" << endl;
    }
}

