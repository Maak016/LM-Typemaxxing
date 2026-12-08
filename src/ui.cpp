#include "ui.h"

int interface::defaults::window_height = 360;
int interface::defaults::window_width = 1150;

float interface::defaults::font_scale_for_main_cont = 1.5f;

ImVec4 color_correct = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
ImVec4 color_wrong = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
ImVec4 color_neutral = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

ImVec4 interface::defaults::text_colors[3] = { color_wrong, color_correct, color_neutral };

float interface::defaults::spacing_between_chars = 1.0f;
float interface::defaults::spacing_between_words = 15.0f;


void interface::init() {
	opengl_glfw_init();
	imgui_init();
}

void interface::opengl_glfw_init() {
	if (glfwInit() != GLFW_TRUE) return;

	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	this->display_window = glfwCreateWindow(defaults::window_width, defaults::window_height, "typing_test_yes", nullptr, nullptr);
	if (!display_window) return;

	glfwMakeContextCurrent(display_window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return;

	glfwSetTime(0);
}

void interface::imgui_init() {
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

	ImGui_ImplGlfw_InitForOpenGL(this->display_window, true);
	ImGui_ImplOpenGL3_Init();

	ImFont* def_font = io.Fonts->AddFontFromFileTTF("assets/fonts/CascadiaCode-jEZzj.ttf", 20.0f);
}

void interface::load_element_render_func(void(*func)(void)) {
	this->gui_element_func = func;
}

void interface::update() {
	opengl_glfw_update();
	imgui_update();
	render();
}

void interface::opengl_glfw_update() {
	glfwPollEvents();

	glClear(GL_COLOR_BUFFER_BIT);
	glClearColor(0.3f, 0.3f, 0.3f, 0.5f);
}

void interface::imgui_update() {
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	main_content_space_setup();
	if (this->gui_element_func) gui_element_func();
	main_content_space_end();
}

void interface::main_content_space_setup() {
	ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground |
		ImGuiWindowFlags_NoResize;

	ImGui::SetNextWindowSize(ImVec2(defaults::window_width, defaults::window_height));
	ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));

	ImGui::SetNextWindowFocus();

	ImGui::Begin("app_content", NULL, window_flags);
}

void interface::main_content_space_end() {
	ImGui::End();
}

void interface::render() {
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	glfwSwapBuffers(display_window);
}

void interface::shutdown() {
	imgui_shutdown();
	opengl_glfw_shutdown();
}

void interface::opengl_glfw_shutdown() {
	glfwDestroyWindow(this->display_window);
	glfwTerminate();
}

void interface::imgui_shutdown() {
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}

bool interface::glfw_window_should_close() {
	return glfwWindowShouldClose(this->display_window);
}

bool interface::detect_finish_key_combination() {
	if (glfwGetKey(display_window, GLFW_KEY_LEFT_SHIFT) && glfwGetKey(display_window, GLFW_KEY_ENTER)) {
		return true;
	}

	return false;
}

GLFWwindow* interface::get_display_window_ptr() {
	return this->display_window;
}