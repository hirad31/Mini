#pragma once
#include "common.h"

// ============================================================================
//                        FILESYSTEM OPERATIONS MODULE v4.0.0
// ============================================================================

// --- File Info ---
bool fileExists(const string& path);
bool isDirectory(const string& path);
long long fileSize(const string& path);

// --- Read / Write ---
string readFile(const string& path);
bool writeFile(const string& path, const string& content);
bool appendFile(const string& path, const string& content);

// --- File Manipulation ---
bool deleteFile(const string& path);
bool copyFile(const string& src, const string& dst);
bool moveFile(const string& src, const string& dst);

// --- Path Utilities ---
string getFileExtension(const string& path);
string getFileName(const string& path);
string getDirectory(const string& path);

// --- Directory Operations ---
string getCurrentDirectory();
bool changeDirectory(const string& path);
bool createDirectory(const string& path);
vector<string> listFiles(const string& path);
