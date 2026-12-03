#pragma once
#include "common.h"

bool compileMiniPlugin(const string& miniSourcePath, const string& requestedName = "");
bool compileMiniPluginByName(const string& pluginName);
bool loadMiniPlugin(const string& pluginName);
bool executePluginCommand(const string& commandName, const string& arguments);
string getPluginDirectory();
void builtin_dev_help();
