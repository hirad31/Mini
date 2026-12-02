#include "filesystem_ops.h"

// ============================================================================
//                        FILESYSTEM OPERATIONS MODULE v4.0.0
// ============================================================================

// ---------------------------------------------------------------------------
//  File Info
// ---------------------------------------------------------------------------

bool fileExists(const string& path) {
#ifdef _WIN32
    struct _stat buf;
    return (_stat(path.c_str(), &buf) == 0);
#else
    struct stat buf;
    return (stat(path.c_str(), &buf) == 0);
#endif
}

bool isDirectory(const string& path) {
#ifdef _WIN32
    struct _stat buf;
    if (_stat(path.c_str(), &buf) != 0) return false;
    return (buf.st_mode & _S_IFDIR) != 0;
#else
    struct stat buf;
    if (stat(path.c_str(), &buf) != 0) return false;
    return S_ISDIR(buf.st_mode);
#endif
}

long long fileSize(const string& path) {
#ifdef _WIN32
    struct _stat buf;
    if (_stat(path.c_str(), &buf) != 0) return -1;
    return buf.st_size;
#else
    struct stat buf;
    if (stat(path.c_str(), &buf) != 0) return -1;
    return buf.st_size;
#endif
}

// ---------------------------------------------------------------------------
//  Read / Write
// ---------------------------------------------------------------------------

string readFile(const string& path) {
    ifstream file(path);
    if (!file.is_open()) return "";
    stringstream ss;
    ss << file.rdbuf();
    file.close();
    return ss.str();
}

bool writeFile(const string& path, const string& content) {
    ofstream file(path);
    if (!file.is_open()) return false;
    file << content;
    file.close();
    return true;
}

bool appendFile(const string& path, const string& content) {
    ofstream file(path, ios::app);
    if (!file.is_open()) return false;
    file << content;
    file.close();
    return true;
}

// ---------------------------------------------------------------------------
//  File Manipulation
// ---------------------------------------------------------------------------

bool deleteFile(const string& path) {
    if (!fileExists(path)) return false;
#ifdef _WIN32
    return (remove(path.c_str()) == 0);
#else
    return (remove(path.c_str()) == 0);
#endif
}

bool copyFile(const string& src, const string& dst) {
    if (!fileExists(src)) return false;

    ifstream inFile(src, ios::binary);
    if (!inFile.is_open()) return false;

    ofstream outFile(dst, ios::binary);
    if (!outFile.is_open()) {
        inFile.close();
        return false;
    }

    outFile << inFile.rdbuf();
    inFile.close();
    outFile.close();
    return true;
}

bool moveFile(const string& src, const string& dst) {
    if (!fileExists(src)) return false;
#ifdef _WIN32
    if (rename(src.c_str(), dst.c_str()) == 0) return true;
#else
    if (rename(src.c_str(), dst.c_str()) == 0) return true;
#endif
    // Fallback: copy then delete
    if (copyFile(src, dst)) {
        deleteFile(src);
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
//  Path Utilities
// ---------------------------------------------------------------------------

string getFileExtension(const string& path) {
    size_t dot = path.rfind('.');
    if (dot == string::npos) return "";
    return path.substr(dot + 1);
}

string getFileName(const string& path) {
    // Handle both / and \ separators
    size_t pos1 = path.rfind('/');
    size_t pos2 = path.rfind('\\');
    size_t pos = string::npos;
    if (pos1 != string::npos && pos2 != string::npos) {
        pos = (pos1 > pos2) ? pos1 : pos2;
    } else if (pos1 != string::npos) {
        pos = pos1;
    } else {
        pos = pos2;
    }
    if (pos == string::npos) return path;
    return path.substr(pos + 1);
}

string getDirectory(const string& path) {
    size_t pos1 = path.rfind('/');
    size_t pos2 = path.rfind('\\');
    size_t pos = string::npos;
    if (pos1 != string::npos && pos2 != string::npos) {
        pos = (pos1 > pos2) ? pos1 : pos2;
    } else if (pos1 != string::npos) {
        pos = pos1;
    } else {
        pos = pos2;
    }
    if (pos == string::npos) return ".";
    return path.substr(0, pos);
}

// ---------------------------------------------------------------------------
//  Directory Operations
// ---------------------------------------------------------------------------

string getCurrentDirectory() {
#ifdef _WIN32
    char buf[MAX_PATH];
    if (_getcwd(buf, MAX_PATH) != nullptr) {
        return string(buf);
    }
#else
    char buf[PATH_MAX];
    if (getcwd(buf, PATH_MAX) != nullptr) {
        return string(buf);
    }
#endif
    return "";
}

bool changeDirectory(const string& path) {
#ifdef _WIN32
    return (_chdir(path.c_str()) == 0);
#else
    return (chdir(path.c_str()) == 0);
#endif
}

bool createDirectory(const string& path) {
#ifdef _WIN32
    return (_mkdir(path.c_str()) == 0);
#else
    return (mkdir(path.c_str(), 0755) == 0);
#endif
}

vector<string> listFiles(const string& path) {
    vector<string> files;
    string dirPath = path.empty() ? "." : path;

#ifdef _WIN32
    WIN32_FIND_DATAA findData;
    string searchPath = dirPath + "\\*";
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);
    if (hFind == INVALID_HANDLE_VALUE) return files;

    do {
        string name = findData.cFileName;
        if (name == "." || name == "..") continue;
        files.push_back(name);
    } while (FindNextFileA(hFind, &findData));

    FindClose(hFind);
#else
    DIR* dir = opendir(dirPath.c_str());
    if (!dir) return files;

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        string name = entry->d_name;
        if (name == "." || name == "..") continue;
        files.push_back(name);
    }
    closedir(dir);
#endif

    sort(files.begin(), files.end());
    return files;
}
