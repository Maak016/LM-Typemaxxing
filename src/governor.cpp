#include "governor.h"

governor* governor::def_gov_obj_for_gui_func;

bool governor::is_closing_command_true() {
	return interface_object.glfw_window_should_close();
}

void governor::governor_init() {
	srand(time(nullptr));
	def_gov_obj_for_gui_func = this;
}

void governor::app_init() {
	interface_object.init();
	interface_object.load_element_render_func(this->gui_element_func);

	init_core_api_components();
}

void governor::init_core_api_components() {
	glfw_input_wrapper::init(interface_object.get_display_window_ptr());

	core_api_objects.input_tracker_object.init();
	core_api_objects.ref_str_object.init();
	core_api_objects.input_checker_object.init(&core_api_objects.input_tracker_object, &core_api_objects.ref_str_object);
	core_api_objects.perf_analyzer_object.init(&core_api_objects.input_checker_object);
}

void governor::app_update() {
	interface_object.update();
	update_core_api_components();

	restart_on_command();
}

void governor::update_core_api_components() {
	if (core_api_stop_command() && !core_api_shutdown) {
		shutdown_core_api_components();
	}

	core_api_objects.input_tracker_object.record_user_input();
	core_api_objects.input_checker_object.update();
}

bool governor::core_api_stop_command() {
	if (core_api_stopped) return true;

	if (interface_object.detect_finish_key_combination() || core_api_objects.input_checker_object.is_typing_done()) {
		core_api_stopped = true;
		return true;
	}

	return false;
}

void governor::restart_on_command() {
	if (app_restart_command) governor::restart();
}

void governor::app_shutdown() {
	if(!core_api_shutdown) shutdown_core_api_components();
	interface_object.shutdown();
}

void governor::shutdown_core_api_components() {
	core_api_objects.perf_analyzer_object.parse_and_print_summary();

	core_api_shutdown = true;
}

void governor::governor_shutdown() {
	
}

void governor::gui_element_func() {
	int total_num_words = def_gov_obj_for_gui_func->core_api_objects.ref_str_object.get_total_num_words();

	ImGui::SetWindowFontScale(interface::defaults::font_scale_for_main_cont);

	for (int i = 0; i < total_num_words; i++) {
		def_gov_obj_for_gui_func->gui_render_word(i);

		ImGui::SameLine(0.0f, interface::defaults::spacing_between_words);
	}

	ImGui::SetWindowFontScale(1.0f);

	ImGui::NewLine();
	ImGui::NewLine();

	ImGui::Text("Press SPACE to start typing, shift+enter to end.");

	if (def_gov_obj_for_gui_func->core_api_shutdown) {
		ImGui::NewLine();

		def_gov_obj_for_gui_func->display_perf_results();
	}

	def_gov_obj_for_gui_func->app_restart_command = ImGui::Button("Restart");
}

void governor::restart() {
	governor::def_gov_obj_for_gui_func->app_shutdown();
	governor::def_gov_obj_for_gui_func->governor_shutdown();

	*governor::def_gov_obj_for_gui_func = governor();

	governor::def_gov_obj_for_gui_func->governor_init();
	governor::def_gov_obj_for_gui_func->app_init();
}

void governor::gui_render_word(int word_index) {
	int num_chars_in_word = core_api_objects.ref_str_object.get_num_char_of_nth_word(word_index);
	int word_start_idx = core_api_objects.ref_str_object.get_index_of_nth_word(word_index);

	if (word_start_idx == 0) return;

	for (int i = 0; i < num_chars_in_word; i++) {
		int correctness = core_api_objects.input_checker_object.is_input_at_char_correct(word_index, i);
		pick_char_color(correctness);

		std::string text_content = get_text_content(word_start_idx, i);
		ImGui::Text(text_content.c_str());

		ImGui::PopStyleColor();

		ImGui::SameLine(0.0f, interface::defaults::spacing_between_chars);
	}
}

void governor::pick_char_color(int correctness) {
	if (correctness < interface::defaults::WRONG || correctness > interface::defaults::NEUTRAL) return;

	ImGui::PushStyleColor(ImGuiCol_Text, interface::defaults::text_colors[correctness]);
}

std::string governor::get_text_content(int word_offset, int char_idx) {
	std::string result = "";

	result += core_api_objects.ref_str_object.get_char_at_index(word_offset + char_idx);

	return result;
}

void governor::display_perf_results() {
	performance_output output_struct = core_api_objects.perf_analyzer_object.get_perf_output_struct();

	print_session_duration(output_struct.session_duration);
	print_num_words_num_letters(output_struct.num_words, output_struct.num_letters);
	print_wpm(output_struct.wpm);
	print_accu(output_struct.accuracy);
}

void governor::print_session_duration(float duration) {
	std::string text = "Duration: " + std::to_string(duration) + " Seconds";

	ImGui::Text(text.c_str());
}

void governor::print_num_words_num_letters(int words, int letters) {
	std::string text = "Words: " + std::to_string(words) + " | Total inputs: " + std::to_string(letters);

	ImGui::Text(text.c_str());
}

void governor::print_wpm(float wpm) {
	std::string text = "WPM: " + std::to_string(wpm);

	ImGui::Text(text.c_str());
}

void governor::print_accu(float acc) {
	std::string text = "Accuracy: " + std::to_string(acc);

	ImGui::Text(text.c_str());
}