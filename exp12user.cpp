
#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>
#include <limits>
using namespace std;

// Custom Allocator
template <typename T>
class CustomAllocator {
public:
    using value_type = T;

    CustomAllocator() {}

    template <typename U>
    CustomAllocator(const CustomAllocator<U>&) {}

    T* allocate(size_t n) {
        cout << "Allocating memory for "
             << n << " object(s)\n";
        return static_cast<T*>(
            ::operator new(n * sizeof(T))
        );
    }

    void deallocate(T* p, size_t n) {
        cout << "Deallocating memory\n";
        ::operator delete(p);
    }
};

// File Record
struct FileRecord {
    char fileName[50];
    int fileSize;
};

// Add file record
void addFile() {
    FileRecord file;

    cout << "\nEnter File Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name;
    getline(cin, name);

    if (name.empty() || name.length() >= sizeof(file.fileName)) {
        cout << "Invalid file name. Maximum 49 characters.\n";
        return;
    }

    strcpy(file.fileName, name.c_str());

    cout << "Enter File Size (KB): ";
    if (!(cin >> file.fileSize) || file.fileSize < 0) {
        cout << "Invalid file size.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    ofstream outFile("filesystem.dat",
                     ios::binary | ios::app);

    if (outFile) {
        outFile.write(
            reinterpret_cast<char*>(&file),
            sizeof(FileRecord)
        );

        outFile.close();
        cout << "File record added successfully.\n";
    }
    else {
        cout << "Unable to open file.\n";
    }
}

// Display file records
void displayFiles() {
    ifstream inFile("filesystem.dat", ios::binary);

    if (!inFile) {
        cout << "No file records found.\n";
        return;
    }

    FileRecord file;

    cout << "\n--- File System Records ---\n";

    while (inFile.read(
        reinterpret_cast<char*>(&file),
        sizeof(FileRecord))) {

        cout << "File Name : " << file.fileName << endl;
        cout << "File Size : " << file.fileSize << " KB\n";
        cout << "--------------------------\n";
    }

    inFile.close();
}

// Main function
int main() {
    int choice;

    do {
        cout << "\nMINI FILE SYSTEM SIMULATOR\n";
        cout << "1. Add File\n";
        cout << "2. Display Files\n";
        cout << "3. Exit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addFile();
                break;

            case 2:
                displayFiles();
                break;

            case 3:
                cout << "Exiting File System Simulator...\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 3);

    return 0;
}
