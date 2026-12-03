#include "compiler.h"
#include "filesystem_ops.h"
#include "utilities.h"
#include "errors.h"
#include <fstream>
#include <sstream>

static string shellQuote(const string& s) {
#ifdef _WIN32
    string out = "\"";
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '"') out += '\\';
        out += s[i];
    }
    out += "\"";
    return out;
#else
    string out = "'";
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\'') out += "'\\''";
        else out += s[i];
    }
    out += "'";
    return out;
#endif
}

static string findCompiler() {
    const char* env = getenv("CXX");
    if (env && *env) return string(env);
#ifdef _WIN32
    if (fileExists("C:\\MinGW\\bin\\g++.exe")) return "C:\\MinGW\\bin\\g++.exe";
    if (fileExists("C:\\mingw64\\bin\\g++.exe")) return "C:\\mingw64\\bin\\g++.exe";
#endif
    return "g++";
}

static string findCCompiler(const string& cxx) {
    string candidate = cxx;
    size_t slash = candidate.find_last_of("\\/");
    string dir = (slash == string::npos) ? "" : candidate.substr(0, slash + 1);
    string name = (slash == string::npos) ? candidate : candidate.substr(slash + 1);
    string lower = toLower(name);
    if (lower.find("g++.exe") != string::npos) {
        string gccName = name.substr(0, name.size() - 7) + "gcc.exe";
        string full = dir + gccName;
        if (fileExists(full)) return full;
    }
    if (lower == "g++" || lower == "gxx") return "gcc";
#ifdef _WIN32
    if (fileExists("C:\\MinGW\\bin\\gcc.exe")) return "C:\\MinGW\\bin\\gcc.exe";
    if (fileExists("C:\\mingw64\\bin\\gcc.exe")) return "C:\\mingw64\\bin\\gcc.exe";
#endif
    return "gcc";
}

static bool readBinary(const string& path, vector<unsigned char>& data) {
    ifstream f(path.c_str(), ios::binary);
    if (!f.is_open()) return false;
    f.seekg(0, ios::end);
    streamoff size = f.tellg();
    f.seekg(0, ios::beg);
    if (size < 0 || size > (streamoff)200000000) return false;
    data.resize((size_t)size);
    if (size > 0) f.read((char*)&data[0], size);
    return f.good() || f.eof();
}

static bool readText(const string& path, string& data) {
    ifstream f(path.c_str(), ios::binary);
    if (!f.is_open()) return false;
    stringstream ss; ss << f.rdbuf();
    data = ss.str();
    return true;
}

static void writeByteArray(ostream& out, const char* name, const vector<unsigned char>& data) {
    out << "static const unsigned char " << name << "[] = {\n";
    if (data.empty()) {
        out << "    0\n";
    } else {
        for (size_t i = 0; i < data.size(); ++i) {
            if (i % 16 == 0) out << "    ";
            out << (unsigned int)data[i];
            if (i + 1 != data.size()) out << ", ";
            if (i % 16 == 15 || i + 1 == data.size()) out << "\n";
        }
    }
    out << "};\n";
}

bool compileMiniProgram(const string& sourcePath, const string& outputPath) {
    if (!fileExists(sourcePath)) {
        printError("Source file not found: " + sourcePath);
        return false;
    }

    string miniPath = miniExecutablePath;
#ifdef _WIN32
    if (miniPath.empty() || !fileExists(miniPath)) {
        char exeBuf[MAX_PATH];
        DWORD n = GetModuleFileNameA(NULL, exeBuf, MAX_PATH);
        if (n > 0) miniPath.assign(exeBuf, n);
    }
#elif defined(__APPLE__)
    if (miniPath.empty() || !fileExists(miniPath)) {
        char exeBuf[4096];
        uint32_t n = sizeof(exeBuf);
        if (_NSGetExecutablePath(exeBuf, &n) == 0)
            miniPath = filesystem::absolute(filesystem::path(exeBuf)).string();
    }
#else
    if (miniPath.empty() || !fileExists(miniPath)) {
        char exeBuf[4096];
        ssize_t n = readlink("/proc/self/exe", exeBuf, sizeof(exeBuf) - 1);
        if (n > 0) { exeBuf[n] = '\0'; miniPath.assign(exeBuf); }
    }
#endif
    if (miniPath.empty() || !fileExists(miniPath)) {
        printError("Cannot locate the Mini executable to embed.");
        return false;
    }

    vector<unsigned char> miniData;
    string sourceData;
    if (!readBinary(miniPath, miniData)) {
        printError("Cannot read Mini executable: " + miniPath);
        return false;
    }
    if (!readText(sourcePath, sourceData)) {
        printError("Cannot read Mini source: " + sourcePath);
        return false;
    }

    string outputDir = getDirectory(outputPath);
    if (outputDir.empty()) outputDir = ".";
#ifdef _WIN32
    string tempCpp = outputDir + "\\." + getFileName(outputPath) + ".mini_stub.c";
#else
    string tempCpp = outputDir + "/." + getFileName(outputPath) + ".mini_stub.c";
#endif

    ofstream out(tempCpp.c_str(), ios::binary);
    if (!out.is_open()) {
        printError("Cannot create compiler stub: " + tempCpp);
        return false;
    }

#ifdef _WIN32
    out << "#include <windows.h>\n#include <stdio.h>\n#include <string.h>\n\n";
#else
    out << "#include <sys/wait.h>\n#include <sys/stat.h>\n#include <unistd.h>\n#include <stdio.h>\n#include <string.h>\n\n";
#endif
    writeByteArray(out, "mini_exe_data", miniData);
    out << "static const size_t mini_exe_size = sizeof(mini_exe_data);\n";
    writeByteArray(out, "mini_source_data", vector<unsigned char>(sourceData.begin(), sourceData.end()));
    out << "static const size_t mini_source_size = " << sourceData.size() << ";\n\n";

#ifdef _WIN32
    out << R"MINISTUB(
static int writeFile(const char* path, const unsigned char* data, size_t size) {
    FILE* f = fopen(path, "wb");
    if (!f) return 0;
    if (size > 0 && fwrite(data, 1, size, f) != size) { fclose(f); return 0; }
    fclose(f);
    return 1;
}

static void moduleDir(char* out, size_t cap) {
    DWORD n = GetModuleFileNameA(NULL, out, (DWORD)cap);
    if (!n || n >= cap) { strcpy(out, "."); return; }
    while (n > 0 && out[n - 1] != '\\' && out[n - 1] != '/') --n;
    if (n == 0) { strcpy(out, "."); return; }
    out[n - 1] = '\0';
}

static int runChild(const char* exePath, const char* sourcePath) {
    char cmd[32768];
    snprintf(cmd, sizeof(cmd), "\"%s\" \"%s\"", exePath, sourcePath);
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);
    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) return -1;
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)code;
}

int main() {
    char dir[MAX_PATH];
    moduleDir(dir, MAX_PATH);
    char exePath[MAX_PATH];
    char srcPath[MAX_PATH];
    DWORD pid = GetCurrentProcessId();
    snprintf(exePath, MAX_PATH, "%s\\.mini_embedded_%lu.exe", dir, (unsigned long)pid);
    snprintf(srcPath, MAX_PATH, "%s\\.mini_embedded_%lu.mini", dir, (unsigned long)pid);

    if (!writeFile(exePath, mini_exe_data, mini_exe_size)) return 3;
    if (!writeFile(srcPath, mini_source_data, mini_source_size)) return 4;

    int code = runChild(exePath, srcPath);
    DeleteFileA(srcPath);
    DeleteFileA(exePath);
    return code < 0 ? 5 : code;
}
)MINISTUB";
#else
    out << R"MINISTUB(
static int writeFile(const char* path, const unsigned char* data, size_t size) {
    FILE* f = fopen(path, "wb");
    if (!f) return 0;
    if (size > 0 && fwrite(data, 1, size, f) != size) { fclose(f); return 0; }
    fclose(f);
    return 1;
}

static void moduleDir(char* out, size_t cap, const char* argv0) {
    if (!argv0 || !*argv0) { strcpy(out, "."); return; }
    size_t len = strlen(argv0);
    size_t slash = len;
    while (slash > 0 && argv0[slash - 1] != '/') --slash;
    if (slash == 0) {
        if (!getcwd(out, cap)) strcpy(out, ".");
        return;
    }
    size_t copyLen = slash - 1;
    if (copyLen >= cap) copyLen = cap - 1;
    memcpy(out, argv0, copyLen);
    out[copyLen] = '\0';
}

int main(int argc, char** argv) {
    char dir[4096];
    moduleDir(dir, sizeof(dir), (argc > 0) ? argv[0] : NULL);
    char exePath[4096];
    char srcPath[4096];
    snprintf(exePath, sizeof(exePath), "%s/.mini_embedded_%ld", dir, (long)getpid());
    snprintf(srcPath, sizeof(srcPath), "%s/.mini_embedded_%ld.mini", dir, (long)getpid());

    if (!writeFile(exePath, mini_exe_data, mini_exe_size)) return 3;
    if (!writeFile(srcPath, mini_source_data, mini_source_size)) return 4;
    chmod(exePath, 0700);

    pid_t pid = fork();
    if (pid < 0) { unlink(srcPath); unlink(exePath); return 5; }
    if (pid == 0) {
        execl(exePath, exePath, srcPath, (char*)NULL);
        _exit(127);
    }
    int status = 1;
    waitpid(pid, &status, 0);
    unlink(srcPath);
    unlink(exePath);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 5;
}
)MINISTUB";
#endif

    out.close();

    string compiler = findCompiler();
    string stubCompiler = findCCompiler(compiler);
#ifdef _WIN32
    string command = shellQuote(stubCompiler) + " -std=c11 -O2 -static " + shellQuote(tempCpp) + " -o " + shellQuote(outputPath);
#else
    string command = shellQuote(stubCompiler) + " -std=c11 -O2 " + shellQuote(tempCpp) + " -o " + shellQuote(outputPath);
#endif

    cout << colorize("[Mini] Compiling: ", COLOR_CYAN) << sourcePath << endl;
    int rc = system(command.c_str());
    remove(tempCpp.c_str());
    if (rc != 0) {
        printError("C++ compiler failed while creating the executable.");
        return false;
    }
    cout << colorize("[Mini] Created: ", COLOR_BRIGHT_GREEN) << outputPath << endl;
    return true;
}
