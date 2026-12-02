#pragma once
#include "common.h"
#include "utilities.h"

// Print functions
void builtin_print(vector<string> args);
void builtin_println(vector<string> args);
void builtin_print_nl(vector<string> args);
void builtin_print_hex(vector<string> args);
void builtin_print_bin(vector<string> args);
void builtin_print_oct(vector<string> args);
void builtin_print_float(vector<string> args);
void builtin_print_table(vector<string> args);

// Input functions
void builtin_input(vector<string> args);
void builtin_input_int(vector<string> args);
void builtin_input_str(vector<string> args);
void builtin_input_char(vector<string> args);
void builtin_input_bool(vector<string> args);

// System functions
void builtin_clear(vector<string> args);
void builtin_cd(vector<string> args);
void builtin_pwd(vector<string> args);
void builtin_edit(vector<string> args);
void builtin_key_pressed(vector<string> args);
void builtin_mouse_pressed(vector<string> args);
void builtin_mouse_clicked(vector<string> args);
void builtin_mouse_position(vector<string> args);
void builtin_rand(vector<string> args);
void builtin_randrange(vector<string> args);
void builtin_rand_float(vector<string> args);
void builtin_rand_str(vector<string> args);
void builtin_rand_choice(vector<string> args);
void builtin_sleep(vector<string> args);
void builtin_sleep_sec(vector<string> args);
void builtin_wait(vector<string> args);
void builtin_stop(vector<string> args);
void builtin_gotoxy(vector<string> args);
void builtin_color(vector<string> args);
void builtin_key(vector<string> args);
void builtin_key_wait(vector<string> args);
void builtin_beep(vector<string> args);
void builtin_exit(vector<string> args);

// String functions
void builtin_str_len(vector<string> args);
void builtin_str_substr(vector<string> args);
void builtin_str_replace(vector<string> args);
void builtin_str_contains(vector<string> args);
void builtin_str_find(vector<string> args);
void builtin_str_starts_with(vector<string> args);
void builtin_str_ends_with(vector<string> args);
void builtin_str_trim(vector<string> args);
void builtin_str_upper(vector<string> args);
void builtin_str_lower(vector<string> args);
void builtin_str_capitalize(vector<string> args);
void builtin_str_repeat(vector<string> args);
void builtin_str_split(vector<string> args);
void builtin_str_join(vector<string> args);
// v4.0.0 new string functions
void builtin_str_reverse(vector<string> args);
void builtin_str_count(vector<string> args);
void builtin_str_index_of(vector<string> args);

// Math functions
void builtin_math_sin(vector<string> args);
void builtin_math_cos(vector<string> args);
void builtin_math_tan(vector<string> args);
void builtin_math_sin_deg(vector<string> args);
void builtin_math_cos_deg(vector<string> args);
void builtin_math_tan_deg(vector<string> args);
void builtin_math_sqrt(vector<string> args);
void builtin_math_pow(vector<string> args);
void builtin_math_abs(vector<string> args);
void builtin_math_min(vector<string> args);
void builtin_math_max(vector<string> args);
void builtin_math_clamp(vector<string> args);
void builtin_math_gcd(vector<string> args);
void builtin_math_lcm(vector<string> args);
void builtin_math_factorial(vector<string> args);
void builtin_math_fibonacci(vector<string> args);
void builtin_math_is_prime(vector<string> args);
void builtin_math_lerp(vector<string> args);
void builtin_math_floor(vector<string> args);
void builtin_math_ceil(vector<string> args);
void builtin_math_round(vector<string> args);
// v4.0.0 new math functions
void builtin_math_log(vector<string> args);
void builtin_math_log2(vector<string> args);
void builtin_math_log10(vector<string> args);
void builtin_math_sign(vector<string> args);

// Array functions
void builtin_len(vector<string> args);
void builtin_array_push(vector<string> args);
void builtin_array_push_str(vector<string> args);
void builtin_array_push_float(vector<string> args);
void builtin_array_pop(vector<string> args);
void builtin_array_pop_str(vector<string> args);
void builtin_array_pop_float(vector<string> args);
void builtin_array_size(vector<string> args);
void builtin_array_sort(vector<string> args);
void builtin_array_reverse(vector<string> args);
void builtin_array_contains(vector<string> args);
void builtin_array_clear(vector<string> args);
void builtin_array_at(vector<string> args);
void builtin_array_index_of(vector<string> args);

// Dictionary functions
void builtin_dict_set(vector<string> args);
void builtin_dict_get(vector<string> args);
void builtin_dict_remove(vector<string> args);
void builtin_dict_contains(vector<string> args);
void builtin_dict_keys(vector<string> args);
void builtin_dict_size(vector<string> args);
void builtin_dict_clear(vector<string> args);

// File functions
void builtin_file_read(vector<string> args);
void builtin_file_write(vector<string> args);
void builtin_file_append(vector<string> args);
void builtin_file_exists(vector<string> args);
void builtin_file_size(vector<string> args);
void builtin_file_delete(vector<string> args);
void builtin_file_copy(vector<string> args);
void builtin_file_move(vector<string> args);
void builtin_file_list(vector<string> args);

// System functions
void builtin_system(vector<string> args);
void builtin_debug(vector<string> args);
void builtin_trace(vector<string> args);
void builtin_quiet(vector<string> args);
void builtin_warnings(vector<string> args);
void builtin_color_output(vector<string> args);
void builtin_time(vector<string> args);
void builtin_clock(vector<string> args);
void builtin_help(vector<string> args);

// v4.0.0 new collection higher-order functions
void builtin_map_func(vector<string> args);
void builtin_filter_func(vector<string> args);
void builtin_reduce_func(vector<string> args);
void builtin_for_each(vector<string> args);
void builtin_find_func(vector<string> args);
void builtin_assert_func(vector<string> args);

// Hash functions (built-in)
void builtin_md5(vector<string> args);
void builtin_sha1(vector<string> args);
void builtin_hash(vector<string> args);
