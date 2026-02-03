#include <fstream>
#include <glad/glad.h> // include glad to get all the required OpenGL headers
#include <iostream>
#include <sstream>
#include <string>

#include "shader.h"

int static create_shader(GLenum shader_type, const char* shader_source, unsigned int* resulting_shader_id) {
    const char* error_type;
    if (shader_type == GL_VERTEX_SHADER) {
        error_type = "VERTEX";
    }
    else if (shader_type == GL_FRAGMENT_SHADER) {
        error_type = "FRAGMENT";
    }
    else {
        error_type = "UNKNOWN";
    }
    if (resulting_shader_id == NULL) {
        std::cout << "need to pass a shader id" << std::endl;
        return -1;
    }
    unsigned int shader;
    shader = glCreateShader(shader_type);
    // These two, not sure if they return an error value
    glShaderSource(shader, 1, &shader_source, NULL);
    glCompileShader(shader);
    int success;
    // This one, not sure if they return an error value
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint log_length;
        // This one, not sure if they return an error value
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
        GLchar* info_log = (GLchar*)malloc(log_length);
        if (info_log == NULL) {
            std::cout << "malloc in create shader did not allocate memory" << std::endl;
            return -1;
        }
        // This one, not sure if they return an error value
        glGetShaderInfoLog(shader, log_length, NULL, info_log);
        std::cout << "ERROR::SHADER::" << error_type << "::COMPILATION_FAILED\n" << info_log << std::endl;
        free(info_log);
        return -1;
    }
    *resulting_shader_id = shader;
    return 0;
}

int static create_program(unsigned int vertex_shader_id, unsigned int fragment_shader_id, unsigned int* resulting_program_id) {
    if (resulting_program_id == NULL) {
        std::cout << "program id integer was not passed" << std::endl;
        return -1;
    }
    unsigned int shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader_id);
    glAttachShader(shader_program, fragment_shader_id);
    glLinkProgram(shader_program);
    int success;
    glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint log_length;
        glGetProgramiv(shader_program, GL_INFO_LOG_LENGTH, &log_length);
        GLchar* info_log = (GLchar*)malloc(log_length);
        if (info_log == NULL) {
            std::cout << "malloc in create_program did not allocate memory" << std::endl;
            return -1;
        }
        // This one, not sure if they return an error value
        glGetProgramInfoLog(shader_program, log_length, NULL, info_log);
        std::cout << "ERROR::PROGRAM::SHADER::LINKING_FAILED\n" << info_log << std::endl;
        free(info_log);
        return -1;
    }
    *resulting_program_id = shader_program;
    return 0;
}

Shader::Shader() {
    this->id = 0;
}

Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;
    // ensure ifstream objects can throw exceptions:
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        // open files
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);
        std::stringstream vShaderStream, fShaderStream;
        // read file's buffer contents into streams
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        // close file handlers
        vShaderFile.close();
        fShaderFile.close();
        // convert stream into string
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch (std::ifstream::failure e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
        throw std::invalid_argument("ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ");
    }
    const char* vertex_shader_source = vertexCode.c_str();
    const char* fragment_shader_source = fragmentCode.c_str();

    int status;
    unsigned int vertex_shader;
    status = create_shader(GL_VERTEX_SHADER, vertex_shader_source, &vertex_shader);
    if (status != 0) {
        throw std::invalid_argument("Failed to create the vertex shader");
    }

    unsigned int fragment_shader;
    status = create_shader(GL_FRAGMENT_SHADER, fragment_shader_source, &fragment_shader);
    if (status != 0) {
        throw std::invalid_argument("Failed to create the fragment shader");
    }

    unsigned int shader_program;
    status = create_program(vertex_shader, fragment_shader, &shader_program);
    if (status != 0) {
        throw std::invalid_argument("Failed to create the shader program");
    }
    this->id = shader_program;

    // delete the shaders as they're linked into our program now and no longer necessary
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    return;
}

void Shader::use() const {
    glUseProgram(this->id);
}

void Shader::setBool(const std::string& name, bool value) const
{
    glUniform1i(glGetUniformLocation(this->id, name.c_str()), (int)value);
}

void Shader::setInt(const std::string& name, int value) const
{
    glUniform1i(glGetUniformLocation(this->id, name.c_str()), value);
}

void Shader::setFloat(const std::string& name, float value) const
{
    glUniform1f(glGetUniformLocation(this->id, name.c_str()), value);
}
