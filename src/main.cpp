#include <cstdio>
#include <filesystem>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "shader.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

float triangle_vertices[] = {
	-0.5f, -0.5f, 0.0f,
	 0.5f, -0.5f, 0.0f,
	 0.0f,  0.5f, 0.0f
};

float left_triangle_vertices[] = {
	-1.0f, -0.5f, 0.0f, // bottom left
	-0.5f,  0.5f, 0.0f, // top middle
	 0.0f, -0.5f, 0.0f, // bottom right
};

float right_triangle_vertices[] = {
	0.0f, -0.5f, 0.0f, // bottom left
	0.5f,  0.5f, 0.0f, // top middle
	1.0f, -0.5f, 0.0f, // bottom right
};

float two_triangles_vertices[] = {
	-1.0f, -0.5f, 0.0f, // bottom left
	-0.5f,  0.5f, 0.0f, // top middle
	 0.0f, -0.5f, 0.0f, // bottom right

	 0.0f, -0.5f, 0.0f, // bottom left
	 0.5f,  0.5f, 0.0f, // top middle
	 1.0f, -0.5f, 0.0f, // bottom right
};

float rectangle_not_good_vertices[] = {
	// first triangle
	 0.5f,  0.5f, 0.0f,  // top right
	 0.5f, -0.5f, 0.0f,  // bottom right
	-0.5f,  0.5f, 0.0f,  // top left 
	// second triangle
	 0.5f, -0.5f, 0.0f,  // bottom right
	-0.5f, -0.5f, 0.0f,  // bottom left
	-0.5f,  0.5f, 0.0f   // top left
};

float rectangle_vertices[] = {
	 0.5f,  0.5f, 0.0f,  // top right
	 0.5f, -0.5f, 0.0f,  // bottom right
	-0.5f, -0.5f, 0.0f,  // bottom left
	-0.5f,  0.5f, 0.0f   // top left 
};
unsigned int rectangle_vert_indices[] = {  // note that we start from 0!
	0, 1, 3,   // first triangle
	1, 2, 3    // second triangle
};

float triangle_vertices_with_colors[] = {
	// positions         // colors
	 0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
	-0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
	 0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top 
};

float rectangle_vertices_with_colors_and_coords[] = {
	// positions          // colors           // texture coords
	 0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
	 0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
	-0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
	-0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
};

float triangle_vertices_with_tex_coords[] = {
	-0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
	 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
	 0.0f,  0.5f, 0.0f, 0.5f, 1.0f
};

const char* vertex_shader_source = "#version 330 core\n"
	"layout (location = 0) in vec3 aPos;\n"
	"layout (location = 1) in vec3 aColor;\n"
	//"out vec4 vertexColor;\n"
	"out vec3 ourColor;\n" // output a color to the fragment shader
	"void main()\n"
	"{\n"
	"    gl_Position = vec4(aPos, 1.0);\n"
	//"    vertexColor = vec4(0.5, 0.0, 0.0, 1.0);\n"
	"    ourColor = aColor;\n"
	"}\0";

const char* fragment_shader_source = "#version 330 core\n"
	"out vec4 FragColor;\n"
	//"in vec4 vertexColor;\n"
	//"uniform vec4 ourColor;\n"
	"in vec3 ourColor;\n"
	"void main()\n"
	"{\n"
	"    FragColor = vec4(ourColor, 1.0);\n"
	"}\0";

struct WindowSettings {
	int width;
	int height;
};

void static framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

void static process_input(GLFWwindow * window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
}

int main(void) {
	WindowSettings window_settings = {
		800,
		600,
	};

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(window_settings.width, window_settings.height, "LearnOpenGL", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window." << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD." << std::endl;
		return -1;
	}
	std::cout << "before: " << window_settings.width << " " << window_settings.height << std::endl;
	glfwGetFramebufferSize(window, &window_settings.width, &window_settings.height);
	std::cout << "after: " << window_settings.width << " " << window_settings.height << std::endl;
	glViewport(0, 0, window_settings.width, window_settings.height);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	unsigned int vertex_array_object;
	glGenVertexArrays(1, &vertex_array_object);
	glBindVertexArray(vertex_array_object);

	unsigned int vertex_buffer_object;
	glGenBuffers(1, &vertex_buffer_object);
	glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object);
	glBufferData(GL_ARRAY_BUFFER, sizeof(rectangle_vertices_with_colors_and_coords), rectangle_vertices_with_colors_and_coords, GL_STATIC_DRAW);

	unsigned int element_buffer_object;
	glGenBuffers(1, &element_buffer_object);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer_object);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(rectangle_vert_indices), rectangle_vert_indices, GL_STATIC_DRAW);

	int nrAttributes;
	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
	std::cout << "Maximum nr of vertex attributes supported: " << nrAttributes << std::endl;

	int width, height, nrChannels;
	unsigned char* data = stbi_load("assets/container.jpg", &width, &height, &nrChannels, 0);

	unsigned int texture;
	glGenTextures(1, &texture);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	} else {
		std::cout << "Failed to create texture" << std::endl;
		return -1;
	}
	stbi_image_free(data);

	stbi_set_flip_vertically_on_load(true);
	unsigned char* data2 = stbi_load("assets/awesomeface.png", &width, &height, &nrChannels, 0);

	unsigned int texture2;
	glGenTextures(1, &texture2);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, texture2);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	if (data2) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data2);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cout << "Failed to create texture" << std::endl;
		return -1;
	}
	stbi_image_free(data2);

	/*int status;
	unsigned int vertex_shader;
	status = create_shader(GL_VERTEX_SHADER, vertex_shader_source, &vertex_shader);
	if (status != 0) {
		return -1;
	}*/

	/*unsigned int fragment_shader;
	status = create_shader(GL_FRAGMENT_SHADER, fragment_shader_source, &fragment_shader);
	if (status != 0) {
		return -1;
	}*/

	/*unsigned int shader_program;
	status = create_program(vertex_shader, fragment_shader, &shader_program);
	if (status != 0) {
		return -1;
	}*/

	/*int vertex_color_location = glGetUniformLocation(shader_program, "ourColor");
	if (vertex_color_location == -1) {
		std::cout << "vertex_color_location is invalid, check the name of the " <<
			"uniform you are looking for" << std::endl;
		return -1;
	}*/

	//std::cout << "Cwd: " << std::filesystem::current_path() << std::endl;
	Shader shader;
	try {
		shader = Shader("src/shaders/tex_shader.vs", "src/shaders/tex_shader.fs");
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "Construction failed: " << e.what() << std::endl;
	}

	/*Shader shader_yellow;
	try {
		shader_yellow = Shader("../src/shader.vs", "../src/yellow_shader.fs");
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "Construction failed: " << e.what() << std::endl;
	}*/

	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)NULL);
	//glEnableVertexAttribArray(0);

	/*unsigned int vertex_array_object_second;
	glGenVertexArrays(1, &vertex_array_object_second);
	glBindVertexArray(vertex_array_object_second);

	unsigned int vertex_buffer_object_second;
	glGenBuffers(1, &vertex_buffer_object_second);
	glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object_second);
	glBufferData(GL_ARRAY_BUFFER, sizeof(right_triangle_vertices), right_triangle_vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)NULL);
	glEnableVertexAttribArray(0);*/

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)NULL);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	shader.use();
	glUniform1i(glGetUniformLocation(shader.id, "texture1"), 0);
	shader.setInt("texture2", 1);
	//shader_yellow.use();
	//glUseProgram(shader_program);
	//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	//glDrawArrays(GL_TRIANGLES, 0, 3);
	float mix = 0.2;
	bool up_key_pressed_down = false;
	bool down_key_pressed_down = false;

	while (!glfwWindowShouldClose(window)) {
		
		process_input(window);
		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && !up_key_pressed_down && !down_key_pressed_down) {
			//glfwWaitEventsTimeout(0.7);
			mix += 0.1;
			if (mix > 1.0) {
				mix = 1.0;
			}
			up_key_pressed_down = true;
		}
		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_RELEASE) {
			up_key_pressed_down = false;
		}
		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS && !down_key_pressed_down && !up_key_pressed_down) {
			//glfwWaitEventsTimeout(0.7);
			mix -= 0.1;
			if (mix < 0.0) {
				mix = 0.0;
			}
			down_key_pressed_down = true;
		}
		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_RELEASE) {
			down_key_pressed_down = false;
		}
		shader.setFloat("mixValue", mix);
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		//glUseProgram(shader_program);
		//shader.use();
		//shader.setFloat("flip", -1.0f);
		//shader.setFloat("slide", 0.0f);
		//shader_yellow.use();
		//float time_value = glfwGetTime();
		//float green_value = sin(time_value) / 2.0f + 0.5f;
		//glUniform4f(vertex_color_location, 0.0f, green_value, 0.0f, 0.0f);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, texture2);

		glBindVertexArray(vertex_array_object);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer_object);
		
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		//glDrawArrays(GL_TRIANGLES, 0, 3);

		//shader_yellow.use();
		//shader_yellow.setFloat("flip", 1.0f);
		//shader_yellow.setFloat("slide", 0.0f);
		//glBindVertexArray(vertex_array_object_second);
		//glDrawArrays(GL_TRIANGLES, 0, 3);
		
		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glfwTerminate();
	return 0;
}
