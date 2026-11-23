// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <shader.hpp>

#define UNIFORM_LOC() this->get_uniform_location(uniform_name)

namespace fre2d {
Shader::Shader() noexcept {
  this->_program_id = std::make_shared<GLuint>(0);
}

Shader::Shader(
  char const* vertex_shader, char const* fragment_shader
) noexcept {
  this->_program_id = std::make_shared<GLuint>(0);
  this->initialize(vertex_shader, fragment_shader);
}

Shader::Shader(GLuint program_id) noexcept
    : _program_id{std::make_shared<GLuint>(program_id)} {}

Shader::~Shader() noexcept {
  this->release();
}

void Shader::initialize(
  char const* vertex_shader, char const* fragment_shader
) noexcept {
  // probably enough for most cases
  char error_log[detail::shader::info_log_size];
  GLint success;

  GLuint vertex_id = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex_id, 1, &vertex_shader, NULL);
  glCompileShader(vertex_id);
  glGetShaderiv(vertex_id, GL_COMPILE_STATUS, &success);
  if(!success) {
    glGetShaderInfoLog(
      vertex_id, detail::shader::info_log_size, NULL, error_log
    );
    std::cerr << "fre2d error: vertex shader compilation failed (" << vertex_id
              << " " << error_log << ")\n";
    // TODO: vertex shader compilation failed; use custom log, use colorized.
  }

  GLuint fragment_id = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment_id, 1, &fragment_shader, NULL);
  glCompileShader(fragment_id);
  glGetShaderiv(fragment_id, GL_COMPILE_STATUS, &success);
  if(!success) {
    glGetShaderInfoLog(
      fragment_id, detail::shader::info_log_size, NULL, error_log
    );
    std::cerr << "fre2d error: fragment shader compilation failed ("
              << fragment_id << " " << error_log << ")\n";
    // TODO: fragment shader compilation failed; use custom log, use colorized.
  }

  *this->_program_id = glCreateProgram();
  glAttachShader(this->get_program_id(), vertex_id);
  glAttachShader(this->get_program_id(), fragment_id);
  glLinkProgram(this->get_program_id());
  glGetProgramiv(this->get_program_id(), GL_LINK_STATUS, &success);
  if(!success) {
    glGetProgramInfoLog(
      this->get_program_id(), detail::shader::info_log_size, NULL, error_log
    );
    std::cerr << "fre2d error: shader program linking failed ("
              << this->get_program_id() << " " << error_log << ")\n";
    // TODO: shader program link stage failed; use custom log, use colorized.
  }

  glDeleteShader(vertex_id);
  glDeleteShader(fragment_id);

#if defined(__EMSCRIPTEN__) || defined(FRE2D_EMSCRIPTEN)
  GLuint const ubo_idx =
    glGetUniformBlockIndex(this->get_program_id(), "PointLights");
  if(ubo_idx != GL_INVALID_INDEX) {
    glUniformBlockBinding(this->get_program_id(), ubo_idx, 0);
  }
#endif
}

[[nodiscard]] GLuint const& Shader::get_program_id() const noexcept {
  return *this->_program_id;
}

[[nodiscard]] GLuint Shader::get_uniform_location(
  char const* uniform_name
) const noexcept {
  return glGetUniformLocation(this->get_program_id(), uniform_name);
}

void Shader::use() const noexcept {
  glUseProgram(*this->_program_id);
}

void Shader::load(GLuint program_id) noexcept {
  this->release();
  this->_program_id = std::make_shared<GLuint>(program_id);
}

void Shader::load_override(GLuint program_id) noexcept {
  this->_program_id = std::make_shared<GLuint>(program_id);
}

void Shader::release() noexcept {
  // delete program when shader goes out of scope.
  if(this->get_program_id() != 0 && this->_program_id.use_count() == 1) {
    glDeleteProgram(*this->_program_id);
    *this->_program_id = 0;
  }
}

#if defined(__EMSCRIPTEN__) || defined(FRE2D_EMSCRIPTEN)
void Shader::set_int(char const* uniform_name, GLint value) const noexcept {
  this->use();
  glUniform1i(UNIFORM_LOC(), value);
}

void Shader::set_uint(char const* uniform_name, GLuint value) const noexcept {
  this->use();
  glUniform1ui(UNIFORM_LOC(), value);
}

void Shader::set_float(char const* uniform_name, GLfloat value) const noexcept {
  this->use();
  glUniform1f(UNIFORM_LOC(), value);
}

void Shader::set_double(
  char const* uniform_name, GLdouble value
) const noexcept {
  this->set_float(uniform_name, static_cast<GLfloat>(value));
}

void Shader::set_int_vec2(
  char const* uniform_name, glm::ivec2 const& value
) const noexcept {
  this->use();
  glUniform2iv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_int_vec3(
  char const* uniform_name, glm::ivec3 const& value
) const noexcept {
  this->use();
  glUniform3iv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_int_vec4(
  char const* uniform_name, glm::ivec4 const& value
) const noexcept {
  this->use();
  glUniform4iv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_uint_vec2(
  char const* uniform_name, glm::uvec2 const& value
) const noexcept {
  this->use();
  glUniform2uiv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_uint_vec3(
  char const* uniform_name, glm::uvec3 const& value
) const noexcept {
  this->use();
  glUniform3uiv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_uint_vec4(
  char const* uniform_name, glm::uvec4 const& value
) const noexcept {
  this->use();
  glUniform4uiv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_float_vec2(
  char const* uniform_name, glm::fvec2 const& value
) const noexcept {
  this->use();
  glUniform2fv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_float_vec3(
  char const* uniform_name, glm::fvec3 const& value
) const noexcept {
  this->use();
  glUniform3fv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_float_vec4(
  char const* uniform_name, glm::fvec4 const& value
) const noexcept {
  this->use();
  glUniform4fv(UNIFORM_LOC(), 1, glm::value_ptr(value));
}

void Shader::set_double_vec2(
  char const* uniform_name, glm::dvec2 const& value
) const noexcept {
  this->set_float_vec2(uniform_name, glm::fvec2(value));
}

void Shader::set_double_vec3(
  char const* uniform_name, glm::dvec3 const& value
) const noexcept {
  this->set_float_vec3(uniform_name, glm::fvec3(value));
}

void Shader::set_double_vec4(
  char const* uniform_name, glm::dvec4 const& value
) const noexcept {
  this->set_float_vec4(uniform_name, glm::fvec4(value));
}

void Shader::set_float_mat2x2(
  char const* uniform_name, glm::f32mat2x2 const& value
) const noexcept {
  this->use();
  glUniformMatrix2fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_float_mat2x3(
  char const* uniform_name, glm::f32mat2x3 const& value
) const noexcept {
  this->use();
  glUniformMatrix2x3fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_float_mat2x4(
  char const* uniform_name, glm::f32mat2x4 const& value
) const noexcept {
  this->use();
  glUniformMatrix2x4fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_float_mat3x2(
  char const* uniform_name, glm::f32mat3x2 const& value
) const noexcept {
  this->use();
  glUniformMatrix3x2fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_float_mat3x3(
  char const* uniform_name, glm::f32mat3x4 const& value
) const noexcept {
  this->use();
  glUniformMatrix3fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_float_mat4x2(
  char const* uniform_name, glm::f32mat4x2 const& value
) const noexcept {
  this->use();
  glUniformMatrix4x2fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_float_mat4x3(
  char const* uniform_name, glm::f32mat4x3 const& value
) const noexcept {
  this->use();
  glUniformMatrix4x3fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_float_mat4x4(
  char const* uniform_name, glm::f32mat4x4 const& value
) const noexcept {
  this->use();
  glUniformMatrix4fv(UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_double_mat2x2(
  char const* uniform_name, glm::f64mat2x2 const& value
) const noexcept {
  this->set_float_mat2x2(uniform_name, glm::f32mat2x2(value));
}

void Shader::set_double_mat2x3(
  char const* uniform_name, glm::f64mat2x3 const& value
) const noexcept {
  this->set_float_mat2x3(uniform_name, glm::f32mat2x3(value));
}

void Shader::set_double_mat2x4(
  char const* uniform_name, glm::f64mat2x4 const& value
) const noexcept {
  this->set_float_mat2x4(uniform_name, glm::f32mat2x4(value));
}

void Shader::set_double_mat3x2(
  char const* uniform_name, glm::f64mat3x2 const& value
) const noexcept {
  this->set_float_mat3x2(uniform_name, glm::f32mat3x2(value));
}

void Shader::set_double_mat3x3(
  char const* uniform_name, glm::f64mat3x4 const& value
) const noexcept {
  this->set_float_mat3x3(uniform_name, glm::f32mat3x4(value));
}

void Shader::set_double_mat4x2(
  char const* uniform_name, glm::f64mat4x2 const& value
) const noexcept {
  this->set_float_mat4x2(uniform_name, glm::f32mat4x2(value));
}

void Shader::set_double_mat4x3(
  char const* uniform_name, glm::f64mat4x3 const& value
) const noexcept {
  this->set_float_mat4x3(uniform_name, glm::f32mat4x3(value));
}

void Shader::set_double_mat4x4(
  char const* uniform_name, glm::f64mat4x4 const& value
) const noexcept {
  this->set_float_mat4x4(uniform_name, glm::f32mat4x4(value));
}
#else
void Shader::set_int(char const* uniform_name, GLint value) const noexcept {
  glProgramUniform1i(this->get_program_id(), UNIFORM_LOC(), value);
}

void Shader::set_uint(char const* uniform_name, GLuint value) const noexcept {
  glProgramUniform1ui(this->get_program_id(), UNIFORM_LOC(), value);
}

void Shader::set_float(char const* uniform_name, GLfloat value) const noexcept {
  glProgramUniform1f(this->get_program_id(), UNIFORM_LOC(), value);
}

void Shader::set_double(
  char const* uniform_name, GLdouble value
) const noexcept {
  glProgramUniform1d(this->get_program_id(), UNIFORM_LOC(), value);
}

void Shader::set_int_vec2(
  char const* uniform_name, glm::ivec2 const& value
) const noexcept {
  glProgramUniform2iv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_int_vec3(
  char const* uniform_name, glm::ivec3 const& value
) const noexcept {
  glProgramUniform3iv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_int_vec4(
  char const* uniform_name, glm::ivec4 const& value
) const noexcept {
  glProgramUniform4iv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_uint_vec2(
  char const* uniform_name, glm::uvec2 const& value
) const noexcept {
  glProgramUniform2uiv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_uint_vec3(
  char const* uniform_name, glm::uvec3 const& value
) const noexcept {
  glProgramUniform3uiv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_uint_vec4(
  char const* uniform_name, glm::uvec4 const& value
) const noexcept {
  glProgramUniform4uiv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_float_vec2(
  char const* uniform_name, glm::fvec2 const& value
) const noexcept {
  glProgramUniform2fv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_float_vec3(
  char const* uniform_name, glm::fvec3 const& value
) const noexcept {
  glProgramUniform3fv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_float_vec4(
  char const* uniform_name, glm::fvec4 const& value
) const noexcept {
  glProgramUniform4fv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_double_vec2(
  char const* uniform_name, glm::dvec2 const& value
) const noexcept {
  glProgramUniform2dv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_double_vec3(
  char const* uniform_name, glm::dvec3 const& value
) const noexcept {
  glProgramUniform3dv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_double_vec4(
  char const* uniform_name, glm::dvec4 const& value
) const noexcept {
  glProgramUniform4dv(
    this->get_program_id(), UNIFORM_LOC(), 1, glm::value_ptr(value)
  );
}

void Shader::set_float_mat2x2(
  char const* uniform_name, glm::f32mat2x2 const& value
) const noexcept {
  glProgramUniformMatrix2fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_float_mat2x3(
  char const* uniform_name, glm::f32mat2x3 const& value
) const noexcept {
  glProgramUniformMatrix2x3fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_float_mat2x4(
  char const* uniform_name, glm::f32mat2x4 const& value
) const noexcept {
  glProgramUniformMatrix2x4fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_float_mat3x2(
  char const* uniform_name, glm::f32mat3x2 const& value
) const noexcept {
  glProgramUniformMatrix3x2fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_float_mat3x3(
  char const* uniform_name, glm::f32mat3x4 const& value
) const noexcept {
  glProgramUniformMatrix3fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_float_mat4x2(
  char const* uniform_name, glm::f32mat4x2 const& value
) const noexcept {
  glProgramUniformMatrix4x2fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_float_mat4x3(
  char const* uniform_name, glm::f32mat4x3 const& value
) const noexcept {
  glProgramUniformMatrix4x3fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_float_mat4x4(
  char const* uniform_name, glm::f32mat4x4 const& value
) const noexcept {
  glProgramUniformMatrix4fv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat2x2(
  char const* uniform_name, glm::f64mat2x2 const& value
) const noexcept {
  glProgramUniformMatrix2dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat2x3(
  char const* uniform_name, glm::f64mat2x3 const& value
) const noexcept {
  glProgramUniformMatrix2x3dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat2x4(
  char const* uniform_name, glm::f64mat2x4 const& value
) const noexcept {
  glProgramUniformMatrix2x4dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat3x2(
  char const* uniform_name, glm::f64mat3x2 const& value
) const noexcept {
  glProgramUniformMatrix3x2dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat3x3(
  char const* uniform_name, glm::f64mat3x4 const& value
) const noexcept {
  glProgramUniformMatrix3dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat4x2(
  char const* uniform_name, glm::f64mat4x2 const& value
) const noexcept {
  glProgramUniformMatrix4x2dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat4x3(
  char const* uniform_name, glm::f64mat4x3 const& value
) const noexcept {
  glProgramUniformMatrix4x3dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}

void Shader::set_double_mat4x4(
  char const* uniform_name, glm::f64mat4x4 const& value
) const noexcept {
  glProgramUniformMatrix4dv(
    this->get_program_id(), UNIFORM_LOC(), 1, GL_FALSE, glm::value_ptr(value)
  );
}
#endif

void Shader::set_bool(
  char const* uniform_name, GLboolean value
) const noexcept {
  this->set_int(uniform_name, value);
}

void Shader::set_bool_vec2(
  char const* uniform_name, glm::bvec2 const& value
) const noexcept {
  this->set_int_vec2(uniform_name, value);
}

void Shader::set_bool_vec3(
  char const* uniform_name, glm::bvec3 const& value
) const noexcept {
  this->set_int_vec3(uniform_name, value);
}

void Shader::set_bool_vec4(
  char const* uniform_name, glm::bvec4 const& value
) const noexcept {
  this->set_int_vec4(uniform_name, value);
}
} // namespace fre2d

#undef UNIFORM_LOC