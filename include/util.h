#pragma once

#include "includes.h"

class string_util {
public:
	static std::string read_file(const std::string& file_path);

	static int read_until_char(const std::string s, char target);
	static int read_until_char(const std::string s, char target, int start_idx);

	static bool read_until_newl_continual(const std::string& data, std::string& line_output, int& ref_index);
};

class int_util {
public:
	static int get_random(int min, int max);
};