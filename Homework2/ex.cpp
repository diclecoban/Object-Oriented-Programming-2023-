// kernel.cpp

#include <iostream>
#include <vector>
#include <string>

// Abstract base class representing a file
class File {
public:
    virtual std::string getName() const = 0;
    virtual std::string getType() const = 0;
    virtual void print(int depth = 0) const = 0;
    virtual std::string getContent() const { return ""; }  // Default implementation for non-content files
    virtual void setContent(const std::string& content) {}  // Default implementation for non-content files
    virtual File* clone() const = 0;  // Virtual copy constructor
    virtual ~File() = default;  // Virtual destructor for proper cleanup
};

// Derived class representing a regular file
class RegularFile : public File {
private:
    std::string name;
    std::string content;

public:
    RegularFile(const std::string& n, const std::string& c) : name(n), content(c) {}

    std::string getName() const override { return name; }
    std::string getType() const override { return "Regular File"; }

    void print(int depth = 0) const override {
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";  // Indentation for files
        }
        std::cout << name << " (" << getType() << ")\n";
    }

    std::string getContent() const override { return content; }
    void setContent(const std::string& newContent) override { content = newContent; }

    File* clone() const override {
        return new RegularFile(*this);
    }

    ~RegularFile() override = default;
};

// Derived class representing a linked file
class LinkedFile : public File {
private:
    std::string name;
    std::string targetFileName;

public:
    LinkedFile(const std::string& n, const std::string& target) : name(n), targetFileName(target) {}

    std::string getName() const override { return name; }
    std::string getType() const override { return "Linked File"; }

    void print(int depth = 0) const override {
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";  // Indentation for files
        }
        std::cout << name << " (" << getType() << " -> " << targetFileName << ")\n";
    }

    File* clone() const override {
        return new LinkedFile(*this);
    }

    ~LinkedFile() override = default;
};

// Derived class representing a directory
class Directory : public File {
private:
    std::string name;
    std::vector<File*> files;

public:
    Directory(const std::string& n) : name(n) {}

    std::string getName() const override { return name; }
    std::string getType() const override { return "Directory"; }

    void addFile(File* file) {
        files.push_back(file);
    }

    void print(int depth = 0) const override {
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";  // Indentation for subdirectories
        }
        std::cout << name << " (" << getType() << ")\n";

        // Print files
        for (const auto& file : files) {
            file->print(depth + 1);
        }
    }

    File* clone() const override {
        auto clonedDir = new Directory(*this);
        for (const auto& file : files) {
            clonedDir->addFile(file->clone());
        }
        return clonedDir;
    }

    const File* findFile(const std::string& fileName) const {
        for (const auto& file : files) {
            if (file->getName() == fileName) {
                return file;
            }
        }
        return nullptr;
    }

    void removeFile(const std::string& fileName) {
        files.erase(std::remove_if(files.begin(), files.end(),
            [fileName](File* file) {
                return file->getName() == fileName;
            }), files.end());
    }

    ~Directory() override {
        for (auto& file : files) {
            delete file;
        }
    }
};

// Function to change the current directory
void cd(Directory*& currentDir, const std::string& targetDirName) {
    const File* targetDir = currentDir->findFile(targetDirName);

    if (targetDir && targetDir->getType() == "Directory") {
        currentDir = dynamic_cast<Directory*>(const_cast<File*>(targetDir));
        // Note: const_cast is used to remove const-ness for dynamic_cast
    } else {
        std::cout << "Directory not found: " << targetDirName << std::endl;
    }
}

// Function to list the contents of the current directory
void ls(const Directory* currentDir) {
    currentDir->print();
}

// Function to display the content of a file
void cat(const Directory* currentDir, const std::string& fileName) {
    const File* file = currentDir->findFile(fileName);

    if (file) {
        std::cout << "Content of " << fileName << ":\n" << file->getContent() << std::endl;
    } else {
        std::cout << "File not found: " << fileName << std::endl;
    }
}

// Function to copy a file to a new location
void cp(Directory*& currentDir, const std::string& sourceFileName, const std::string& targetFileName) {
    const File* sourceFile = currentDir->findFile(sourceFileName);

    if (sourceFile) {
        File* clonedFile = sourceFile->clone();
        clonedFile->setContent(sourceFile->getContent());  // Copy content if applicable
        currentDir->addFile(clonedFile);
    } else {
        std::cout << "File not found: " << sourceFileName << std::endl;
    }
}

// Function to create a symbolic link to a file
void link(Directory*& currentDir, const std::string& sourceFileName, const std::string& linkFileName) {
    const File* sourceFile = currentDir->findFile(sourceFileName);

    if (sourceFile) {
        currentDir->addFile(new LinkedFile(linkFileName, sourceFile->getName()));
    } else {
        std::cout << "File not found: " << sourceFileName << std::endl;
    }
}

// Function to create a new directory
void mkdir(Directory*& currentDir, const std::string& newDirName) {
    currentDir->addFile(new Directory(newDirName));
}

// Function to remove a file or directory
void rm(Directory*& currentDir, const std::string& fileName) {
    currentDir->removeFile(fileName);
}

int main() {
    // Create a simple file system structure
    Directory* root = new Directory("Root");

    Directory* dir1 = new Directory("Dir1");
    dir1->addFile(new RegularFile("File1.1", "Content1.1"));
    dir1->addFile(new RegularFile("File1.2", "Content1.2"));

    Directory* dir1_1 = new Directory("Dir1.1");
    dir1_1->addFile(new LinkedFile("Link1.1.1", "File1.1"));

    dir1->addFile(dir1_1);

    root->addFile(dir1);

    // Current working directory
    Directory* currentDir = root;

    // Simulate commands
    cd(currentDir, "Root");
    ls(currentDir);
    cat(currentDir, "File1.1");
    cp(currentDir, "File1.1", "File1.1.copy");
    link(currentDir, "File1.1.copy", "Link1.1.copy");
    mkdir(currentDir, "NewDir");
    ls(currentDir);
    rm(currentDir, "Link1.1.copy");
    ls(currentDir);

    // Clean up
    delete root;

    // Hang (infinite loop) to prevent the kernel from exiting
    while (1) {}

    return 0;
}
