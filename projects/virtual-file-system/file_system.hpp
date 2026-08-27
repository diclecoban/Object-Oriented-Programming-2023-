//
//  Class.hpp
//  DicleOS
//
//  Created by Dicle Sara Çoban on 12.01.2024.
//

#ifndef Class_hpp
#define Class_hpp

#include <iostream>
#include <filesystem>
#include <ctime>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
using namespace std;

class RegularFile;
class LinkedFile;
class Directory;

class File{
public:
    virtual void rm(const string& name) = 0;
    virtual ~File() = default;
    virtual string getName() const{return name;}
    virtual string getType() const = 0;
    virtual size_t getSize() const = 0;
    virtual void cat(const string& fileName) = 0;
    virtual void serialize(ofstream& outFile) const = 0;
    virtual const string getCreationTime() const {
            tm* localTime = localtime(&timeValue);
            ostringstream oss;
            oss << put_time(localTime, "%d/%m/%Y %H:%M:%S");
            return oss.str();
        }
    File() : timeValue(time(0)){}
protected:
    string name;
    size_t size;
    time_t timeValue;
};

class RegularFile : public File{
private:
    string index;
    string name;
    Directory* currentDir;
    Directory* parentDir;
    vector<File*> content;
    vector<char> contentFile;
    size_t size;
public:
    RegularFile() : name(), parentDir(nullptr), File() {}
    RegularFile(string nameV, Directory* parentDir): name(nameV), parentDir(parentDir), File() {}
    RegularFile(string nameV) : name(nameV),File() {}
    void cat(const string& fileName) override;
    void rm(const string& name) override {/* implementation is in directory class*/ }
    void serialize(ofstream& outFile) const override;
    void readContentAndSize() const;
    void addContentLine(const string& line);
    string getName() const override{return name;}
    string getType() const override{return "RegularFile";}
    size_t getSize() const override{return contentFile.size(); }
    size_t setSize(size_t sizeValue) {
        size = sizeValue;
        return size;
    }
    void setContent(vector<char> newContent) {
        contentFile = newContent;
    }
    void copyContent(istream& source, ostream& destination);
    Directory* getParent() const {return parentDir;}
    ~RegularFile() {
        for (auto& file : content)
            delete file;
    }
};

class LinkedFile : public File{
private:
    string name;
    Directory* currentDir;
    Directory* parentDir;
    vector<File*> content;
    vector<char> contentFile;
    File* fileobj;
public:
    LinkedFile(const string& name,File* fileobj)
        : name(name), fileobj(fileobj), File(){}
 //   LinkedFile(const string& name, Directory* parentDir) : name(name), parentDir(parentDir), File(){}
 //   LinkedFile(const string& name): name(name) {}
    void cat(const string& fileName) override;
    void rm(const string& name) override {/* implementation is in directory class*/ }
    void serialize(ofstream& outFile) const override;
    string getName() const override{return name;}
    string getType() const override{return "LinkedFile";}
    void copyContent(string& source, string& destination);
    size_t getSize() const override{return contentFile.size(); }
    void setContent(vector<char> newContent) {
        contentFile = newContent;
    }
    size_t setSize(size_t sizeValue) {
        size = sizeValue;
        return size;
    }
    Directory* getParent() const {return parentDir;}
    ~LinkedFile() {
        for (auto& file : content)
            delete file;
    }
    File* getLinkedFile() const {return fileobj;}
    void setLinkedFile(File* newfileobj) {fileobj = newfileobj;}
};

class Directory : public File{
public:
    Directory(const string nameV, Directory* parent = nullptr)
        : name(nameV), parentDir(parent), File() {}
    string getName() const override{return name;}
    string getType() const override{return "Directory";}
    size_t getSize() const override{return size;}
    void addDirectory(File* directory) {content.push_back(directory);}
    vector<File*> getContent() const {return content;}
    void cd(Directory*& currentDir, const string& targetDirName);
    void rm(const string& name) override;
    void cp(const string& source, const string& newFileName);
    void cat(const string& fileName) override;
    void mkdir(Directory* currentDir, const string& newDirName);
    void serialize(ofstream& outFile) const override;
    void deserialize(ifstream& inFile, Directory* parentDir);
    void link(const string& source, const string& destination);
    void saveDirectoryStructure() const;
    size_t setSize(size_t sizeValue) {
        size = sizeValue;
        return size;
    }
    void ls(int indentation) const;
    void lsRecursive(int indentation) const;
    ~Directory() {
        for (auto& file : content)
            delete file;
    }
private:
    string name;
    vector<File*> content;
    Directory* parentDir;
    File* fileobj;
};

class Shell{
private:
    string command;
    string name;
    Directory* currentDir;
    Directory* parentDir;
public:
    ~Shell() {}
    Shell(Directory* initialDir) : currentDir(initialDir) {}
    string getName() const {return name;}
    void run();
}; 

#endif /* Class_hpp */
