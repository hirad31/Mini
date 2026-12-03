#pragma once

/* Stable C ABI shared by Mini and native plugins. */
#include <stdint.h>

#if defined(_WIN32)
#  if defined(MINI_PLUGIN_BUILD)
#    define MINI_PLUGIN_EXPORT __declspec(dllexport)
#  else
#    define MINI_PLUGIN_EXPORT __declspec(dllimport)
#  endif
#else
#  define MINI_PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*MiniPluginCommand)(const char* arguments);

typedef struct MiniPluginAPI {
    uint32_t abi_version;
    void (*register_command)(const char* command_name, MiniPluginCommand callback);
    void (*print)(const char* text);
    void (*println)(const char* text);
    double (*get_number)(const char* variable_name);
    void (*set_number)(const char* variable_name, double value);
    const char* (*get_string)(const char* variable_name);
    void (*set_string)(const char* variable_name, const char* value);
    void (*report_error)(const char* message);
} MiniPluginAPI;

typedef void (*MiniPluginInit)(MiniPluginAPI* api);

#ifdef __cplusplus
}
#endif
