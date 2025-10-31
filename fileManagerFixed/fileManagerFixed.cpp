#include <iostream>
#include <filesystem>
#include <fstream>
using namespace std;
namespace fs = filesystem;

void printDisk(const string& disk) {
    string diskn = disk + ":\\";

    for (const auto& entry : fs::recursive_directory_iterator(diskn, fs::directory_options::skip_permission_denied)) {
        cout << entry.path().string() << endl;
    }
}

void sortByMask(const string& start, const string& type) {
    for (auto& entry : fs::recursive_directory_iterator(start)) {
        if (entry.is_regular_file() and entry.path().extension() == type) {
            cout << entry.path().string() << endl;
        }
    }
}

class file {
private:
    string path;
public:
    file(string p) {
        path = p;
    }

    void selectMenu() {
        int choice;
        while (true) {
            cout << "Input: 1 to Create; 2 to delete; 3 to rename; 4 to get the size; 0 to quit: ";
            cin >> choice;
            if (choice == 1) {
                createFile();
            }
            if (choice == 2) {
                deleteFile();
            }
            if (choice == 3) {
                renameFile();
            }
            if (choice == 4) {
                sizeFile();
            }
            if (choice == 0) {
                break;
            }
        }
    }

    void createFile() {
        string name;
        cout << "Enter file name: ";
        cin >> name;
        name = name + ".txt";

        fs::path xpath = fs::path(path) / name;

        ofstream file(xpath);
        string content;

        cout << "Input what to write in the file: ";
        cin >> content;
        file << content;

        file.close();
    }

    void deleteFile() {
        fs::remove(path);
    }

    void renameFile() {
        string name;
        cout << "Enter the new name for the file: ";
        cin >> name;

        fs::path oldFile(path);
        fs::path newFile = oldFile.parent_path() / (name + oldFile.extension().string());

        fs::rename(oldFile, newFile);
        path = newFile.string();
    }

    void sizeFile() {
        cout << fs::file_size(path) << " bytes" << endl;
    }
};

class folder {
private:
    string path;
public:
    folder(string p) {
        path = p;
    }

    void selectMenu() {
        int choice;
        while (true) {
            cout << "Input: 1 to Create; 2 to delete; 3 to rename; 4 to get the size; 0 to quit: ";
            cin >> choice;
            if (choice == 1) {
                createFolder();
            }
            if (choice == 2) {
                deleteFolder();
            }
            if (choice == 3) {
                renameFolder();
            }
            if (choice == 4) {
                sizeFolder();
            }
            if (choice == 0) {
                break;
            }
        }
    }

    void createFolder() {
        string name;
        cout << "Enter folder name: ";
        cin >> name;

        fs::path xpath = fs::path(path) / name;

        fs::create_directories(path);
    }

    void deleteFolder() {
        fs::remove_all(path);
    }

    void renameFolder() {
        string name;
        cout << "Enter the new name for the folder: ";
        cin >> name;

        fs::path oldFolder(path);
        fs::path newFolder = oldFolder.parent_path() / name;

        fs::rename(oldFolder, newFolder);
        path = newFolder.string();
    }

    void sizeFolder() {
        uintmax_t totalSize = 0;

        for (auto& entry : fs::recursive_directory_iterator(path))
            if (fs::is_regular_file(entry))
                totalSize += fs::file_size(entry);

        cout << totalSize << " bytes" << endl;
    }
};


int main() {
    while (true) {
        int choice;
        string path;
        cout << "Input: 1 to view all files in a disk; 2 to sort by mask a selected folder; 3 to perform tasks on a file or a folder: ";
        cin >> choice;
        if (choice == 1) {
            string d;
            cout << "Input disk letter: ";
            cin >> d;
            printDisk(d);
        }
        if (choice == 2) {
            string f;
            cout << "Input folder to sort in: ";
            cin >> f;
            string t;
            cout << "Input the type to sort for (.txt, .png): ";
            cin >> t;
            sortByMask(f, t);
        }
        if (choice == 3) {
            cout << "Input: 1 for folder tasks, 2 for file tasks: ";
            cin >> choice;
            cout << "Input the path for manipulations: ";
            cin >> path;
            if (choice == 1) {
                folder x = folder(path);
                x.selectMenu();
            }
            if (choice == 2) {
                file x = file(path);
                x.selectMenu();
            }
        }
    }
}