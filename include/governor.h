#pragma once

#include "includes.h"
#include "typingapp.h"
#include "ui.h"

struct core_api_components {
	user_key_tracker input_tracker_object;
	reference_string ref_str_object;
	input_validator input_checker_object;
	performance_analyzer perf_analyzer_object;
};

class governor {
private:
	interface interface_object;
	
	core_api_components core_api_objects;
	bool core_api_stopped = false;
	bool core_api_shutdown = false;		//To ensure shutdown function only runs once when core_api_stopped

	bool app_restart_command = false;

	void init_core_api_components();

	void update_core_api_components();
	bool core_api_stop_command();

	void restart_on_command();

	void shutdown_core_api_components();

	static governor* def_gov_obj_for_gui_func;

	static void gui_element_func();
	void gui_render_word(int word_index);
	void pick_char_color(int correctness);
	std::string get_text_content(int word_offset, int char_idx);

	void display_perf_results();
	void print_wpm(float wpm);
	void print_accu(float acc);
	void print_num_words_num_letters(int words, int letters);
	void print_session_duration(float duration);
public:
	bool is_closing_command_true();

	void governor_init();

	void app_init();
	void app_update();
	void app_shutdown();

	void governor_shutdown();

	static void restart();
};