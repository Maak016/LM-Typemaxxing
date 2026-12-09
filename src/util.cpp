#include "util.h"

std::string string_util::read_file(const std::string& file_path) {
	std::ifstream input_file(file_path);

	if (!input_file.is_open()) {
		return "";
	}

	std::stringstream input_stream;
	input_stream << input_file.rdbuf();

	std::string input_data = input_stream.str();

	return input_data;
}

int string_util::read_until_char(const std::string s, char target) {
	for (int i = 0; i < s.size(); i++) {
		if (s.at(i) == target) return i;
	}

	return -1;
}

int string_util::read_until_char(const std::string s, char target, int start_idx) {
	if (start_idx >= s.length()) return -1;

	for (int i = start_idx; i < s.size(); i++) {
		if (s.at(i) == target) return i;
	}

	return -1;
}

bool string_util::read_until_newl_continual(const std::string& data, std::string& line_output, int& ref_index) {
	line_output.clear();
	line_output = "";

	for (int i = ref_index; i < data.length(); i++) {
		if (data.at(i) == '\n') {
			ref_index = i + 1;
			return true;
		}

		line_output = line_output + data.at(i);
	}

	return false;
}


int int_util::get_random(int min, int max) {
	int num_numbers_in_range = max - min + 1;

	int base_rand = rand() % num_numbers_in_range;

	return base_rand + min;
}