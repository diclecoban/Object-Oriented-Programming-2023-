//
//  temp.hpp
//  Homework2
//
//  Created by Dicle Sara Çoban on 4.01.2024.
//


class File{
public:
    virtual void rm(const string& name) = 0;
    virtual void cp(const string& source, const string& newFileName) = 0;
    virtual void print() const = 0;
    virtual ~File() = default;
    virtual string getName() const = 0;
    virtual string getType() const = 0;
    virtual void cat(const string& fileName) = 0;
};

class RegularFile;
class LinkedFile;
class Directory;

class RegularFile : public File{
private:
    string index;
    string name;
    Directory* currentDir;
    vector<File*> content;
public:
    RegularFile(string nameV): name(nameV){}
    void cp(const string& source, const string& newFileName) override;
    void cat(const string& fileName) override{
        ifstream file(fileName);
         if (!file.is_open()) {
             std::cerr << "Error: Unable to open file " << fileName << std::endl;
             return;
         }
         string line;
         while (getline(file, line)) {
             cout << line << endl;
         }
         file.close();
    }
    void rm(const string& name) override {/* implementation is in directory class*/ }
    void print() const override {cout << "F " << getName() << endl;}
    string getName() const override{return name;}
    string getType() const override{return "RegularFile";}
    
};

class LinkedFile : public File{
private:
    string name;
    Directory* currentDir;
    vector<File*> content;
public:
    LinkedFile(string nameV): name(nameV){}
    void cp(const string& source, const string& newFileName) override;
    void link(const string& source, const string& destination);
    void cat(const string& fileName) override{
        ifstream file(fileName);
         if (!file.is_open()) {
             std::cerr << "Error: Unable to open file " << fileName << std::endl;
             return;
         }
         string line;
         while (getline(file, line)) {
             cout << line << endl;
         }
         file.close();
    }
    void rm(const string& name) override {/* implementation is in directory class*/ }
    void print() const override {cout << "F -> " << getName() << endl;}
    string getName() const override{return name;}
    string getType() const override{return "LinkedFile";}
};

class Directory : public File{
public:
    Directory(const string nameV, Directory* parent = nullptr)
        : name(nameV), parentDir(parent) {}
    string getName() const override{return name;}
    string getType() const override{return "Directory";}
    void addDirectory(File* directory) {content.push_back(directory);}
    
    vector<File*> getContent() {return content;}
    
    void cd(Directory*& currentDir, const string& targetDirName) {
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
    
    void rm(const string& name) override {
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
    }
    void cp(const string& source, const string& newFileName) override;
    void print() const override {cout << "D " << getName() << endl;}
    void mkdir(Directory* currentDir, const string& newDirName)
    {
        Directory* newDirectory = new Directory(newDirName);
        newDirectory->parentDir = currentDir;
        currentDir->addDirectory(newDirectory);
    }
    void ls() const {
        for (const auto& file : content) {
            file->print();
        }
    }
    ~Directory() {
        for (auto& file : content)
            delete file;
    }
    void cat(const string& fileName) override{
        for (const auto& file : content) {
            if (file->getName() == fileName && file->getType() != "Directory") {
                file->cat(fileName);
                return;
            }
        }
    }
private:
    string name;
    vector<File*> content;
    Directory* parentDir;
};

class Shell{
private:
    string command;
    string name;
    Directory* currentDir;
public:
    
    Shell(Directory* initialDir) : currentDir(initialDir) {}
    
    void run() {
        while (true) {
            cout << "File System Shell> ";
             getline(cin, command);
            
            if (command == "ls"){
                currentDir->ls();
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
            } else if (command == "link") {
                // buralara fonksiyonlar gelecek
            } else if (command == "ls -R") {
                // buralara fonksiyonlar gelecek
            } else if (command.substr(0, 5) == "mkdir") {
                
                string dirName = command.substr(6);
                currentDir->mkdir(currentDir, dirName);
                
            } else if (command.substr(0,2) == "rm") {
                string targetName = command.substr(3);
                currentDir->rm(targetName);
            } else
                throw "wrong command line";
        }
    }
    string getName() const {return name;}
};

int main() {
    try {
        Directory root("root");
        Shell myShell(&root);
        myShell.run();
    } catch (const char* error) {
        cout << error << endl;
    }
}
