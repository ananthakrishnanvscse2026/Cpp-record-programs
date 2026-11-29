#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <memory>

using namespace std;

// Custom Allocator (from Experiment 12)
template <typename T>
class CustomAllocator {
public:
    using value_type = T;

    CustomAllocator() = default;

    template <typename U>
    CustomAllocator(const CustomAllocator<U>&) noexcept {}

    T* allocate(size_t n) {
        cout << "Allocating memory for " << n << " object(s)\n";
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    void deallocate(T* p, size_t n) noexcept {
        cout << "Deallocating memory for " << n << " object(s)\n";
        ::operator delete(p);
    }
};

// File Record
struct FileRecord {
    char fileName[50];
    int fileSize;
};

// Add file record in binary mode
void addFile() {
    FileRecord file{};
    cout << "Enter File Name: ";
    cin >> file.fileName;
    cout << "Enter File Size (KB): ";
    cin >> file.fileSize;

    ofstream outFile("filesystem.dat", ios::binary | ios::app);
    if (!outFile) {
        cout << "Unable to open file.\n";
        return;
    }

    outFile.write(reinterpret_cast<const char*>(&file), sizeof(FileRecord));
    outFile.close();
    cout << "File record added successfully.\n";
}

// Display all file records
void displayFiles() {
    ifstream inFile("filesystem.dat", ios::binary);
    if (!inFile) {
        cout << "No file records found.\n";
        return;
    }

    FileRecord file{};
    cout << "\n--- File System Records ---\n";
    while (inFile.read(reinterpret_cast<char*>(&file), sizeof(FileRecord))) {
        cout << "File Name : " << file.fileName << endl;
        cout << "File Size : " << file.fileSize << " KB\n";
        cout << "--------------------------\n";
    }
    inFile.close();
}

// Delete file record using CustomAllocator vector and binary rewrite
void deleteFiles() {
    char targetName[50];
    cout << "Enter File Name to Delete: ";
    cin >> targetName;

    ifstream inFile("filesystem.dat", ios::binary);
    if (!inFile) {
        cout << "No file records found.\n";
        return;
    }

    vector<FileRecord, CustomAllocator<FileRecord>> keptRecords;
    FileRecord record{};
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&record), sizeof(FileRecord))) {
        if (strcmp(record.fileName, targetName) == 0) {
            found = true;
        } else {
            keptRecords.push_back(record);
        }
    }
    inFile.close();

    if (!found) {
        cout << "File '" << targetName << "' not found.\n";
        return;
    }

    ofstream outFile("filesystem.dat", ios::binary | ios::trunc);
    if (!outFile) {
        cout << "Unable to update file system storage.\n";
        return;
    }

    for (const auto& item : keptRecords) {
        outFile.write(reinterpret_cast<const char*>(&item), sizeof(FileRecord));
    }
    outFile.close();

    cout << "File '" << targetName << "' deleted successfully.\n";
}

int main() {
    int choice;
    do {
        cout << "\nMINI FILE SYSTEM SIMULATOR\n";
        cout << "1. Add File\n";
        cout << "2. Display Files\n";
        cout << "3. Delete Files\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addFile();
                break;
            case 2:
                displayFiles();
                break;
            case 3:
                deleteFiles();
                break;
            case 4:
                cout << "Exiting File System Simulator...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}
