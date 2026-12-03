#pragma once
#include "common.h"

// Polling-style keyboard and mouse helpers.
bool miniKeyDown(const string& key);
bool miniWaitForKey(const string& key);
bool miniMouseDown(const string& button);
bool miniMouseClicked(const string& button);
void updateInputEvents();
string normalizeKeyName(const string& key);
