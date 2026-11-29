// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <glm/glm.hpp>
#include <memory>
#include "config.hpp"
#include "gl_header.hpp"
#include "light.hpp"

namespace fre2d {
namespace detail::shader {
// default shaders are hardcoded, i think it's good approach;
// since not messing with file paths are huge plus and 0.0000001s runtime speed!
// TODO: we might use preprocessor macros instead of relying on runtime booleans
inline constexpr auto default_vertex =
  fre2d_default_glsl_version fre2d_default_buffer_layouts
  R"(
out vec2 TexCoords;
out vec4 Color;
out vec2 FragPos;
)" fre2d_default_uniforms
  R"(
void main() {
  gl_Position = Projection * View * Model * vec4(attr_Position, 0.f, 1.f);
  FragPos = vec2(Model * vec4(attr_Position, 0.f, 1.f));
)" fre2d_default_tex_coords
  R"(
  Color = attr_Color;
}
)";

inline constexpr auto default_fragment = fre2d_default_glsl_version
  R"(
in vec2 TexCoords;
in vec4 Color;
in vec2 FragPos;

out vec4 FragColor;

uniform sampler2D TextureSampler;
uniform bool UseTexture;
uniform bool AffectedByLight;
uniform vec4 TintColor;
)" fre2d_default_lighting_fragment
    fre2d_default_color_func fre2d_default_point_lights_blend_func
  R"(
void main() {
  vec4 default_color = calculate_color(Color * TintColor, TextureSampler, TexCoords, UseTexture);
  /* if UseTexture = 0.0, it will return Color.
     if UseTexture = 1.0, then it will return Color * texture(TextureSampler, TexCoords) */

  FragColor = mix(
    point_lights_blend_func(
      calculate_ambient_light(global_ambient_light),
      default_color.a,
      TextureSampler,
      TexCoords,
      FragPos
    ),
    vec4(1.0, 1.0, 1.0, 1.0),
    1.0 - float(AffectedByLight)
  );
  FragColor *= default_color;
})";

inline constexpr auto info_log_size{512};
inline constexpr bool initialize_now{true};
} // namespace detail::shader

class Shader {
 public:
  Shader() noexcept;

  // currently fre2d does not support reading from file,
  // it's easy to implement but idk. you can use your own approach to read file,
  // then pass it to ctor here.
  Shader(char const* vertex_shader, char const* fragment_shader) noexcept;
  Shader(GLuint program_id) noexcept;
  ~Shader() noexcept;

  void initialize(
    char const* vertex_shader = detail::shader::default_vertex,
    char const* fragment_shader = detail::shader::default_fragment
  ) noexcept;

  [[nodiscard]] GLuint const& get_program_id() const noexcept;
  [[nodiscard]] GLuint get_uniform_location(
    char const* uniform_name
  ) const noexcept;

  void use() const noexcept;

  void load(GLuint program_id) noexcept;
  void load_override(GLuint program_id) noexcept;
  void release() noexcept;

  // we might use just overload `set`, but this is more descriptive imo.
  void set_bool(char const* uniform_name, GLboolean value) const noexcept;
  void set_int(char const* uniform_name, GLint value) const noexcept;
  void set_uint(char const* uniform_name, GLuint value) const noexcept;
  void set_float(char const* uniform_name, GLfloat value) const noexcept;
  void set_double(char const* uniform_name, GLdouble value) const noexcept;

  void set_bool_vec2(
    char const* uniform_name, glm::bvec2 const& value
  ) const noexcept;
  void set_bool_vec3(
    char const* uniform_name, glm::bvec3 const& value
  ) const noexcept;
  void set_bool_vec4(
    char const* uniform_name, glm::bvec4 const& value
  ) const noexcept;

  void set_int_vec2(
    char const* uniform_name, glm::ivec2 const& value
  ) const noexcept;
  void set_int_vec3(
    char const* uniform_name, glm::ivec3 const& value
  ) const noexcept;
  void set_int_vec4(
    char const* uniform_name, glm::ivec4 const& value
  ) const noexcept;

  void set_uint_vec2(
    char const* uniform_name, glm::uvec2 const& value
  ) const noexcept;
  void set_uint_vec3(
    char const* uniform_name, glm::uvec3 const& value
  ) const noexcept;
  void set_uint_vec4(
    char const* uniform_name, glm::uvec4 const& value
  ) const noexcept;

  // yes, OpenGL uses float by default; so we might do not need to mention
  // 'float', however it's good to declare them explicitly, why not?
  void set_float_vec2(
    char const* uniform_name, glm::fvec2 const& value
  ) const noexcept;
  void set_float_vec3(
    char const* uniform_name, glm::fvec3 const& value
  ) const noexcept;
  void set_float_vec4(
    char const* uniform_name, glm::fvec4 const& value
  ) const noexcept;

  void set_double_vec2(
    char const* uniform_name, glm::dvec2 const& value
  ) const noexcept;
  void set_double_vec3(
    char const* uniform_name, glm::dvec3 const& value
  ) const noexcept;
  void set_double_vec4(
    char const* uniform_name, glm::dvec4 const& value
  ) const noexcept;

  void set_float_mat2x2(
    char const* uniform_name, glm::f32mat2x2 const& value
  ) const noexcept;
  void set_float_mat2x3(
    char const* uniform_name, glm::f32mat2x3 const& value
  ) const noexcept;
  void set_float_mat2x4(
    char const* uniform_name, glm::f32mat2x4 const& value
  ) const noexcept;
  void set_float_mat3x2(
    char const* uniform_name, glm::f32mat3x2 const& value
  ) const noexcept;
  void set_float_mat3x3(
    char const* uniform_name, glm::f32mat3x4 const& value
  ) const noexcept;
  void set_float_mat4x2(
    char const* uniform_name, glm::f32mat4x2 const& value
  ) const noexcept;
  void set_float_mat4x3(
    char const* uniform_name, glm::f32mat4x3 const& value
  ) const noexcept;
  void set_float_mat4x4(
    char const* uniform_name, glm::f32mat4x4 const& value
  ) const noexcept;

  void set_double_mat2x2(
    char const* uniform_name, glm::f64mat2x2 const& value
  ) const noexcept;
  void set_double_mat2x3(
    char const* uniform_name, glm::f64mat2x3 const& value
  ) const noexcept;
  void set_double_mat2x4(
    char const* uniform_name, glm::f64mat2x4 const& value
  ) const noexcept;
  void set_double_mat3x2(
    char const* uniform_name, glm::f64mat3x2 const& value
  ) const noexcept;
  void set_double_mat3x3(
    char const* uniform_name, glm::f64mat3x4 const& value
  ) const noexcept;
  void set_double_mat4x2(
    char const* uniform_name, glm::f64mat4x2 const& value
  ) const noexcept;
  void set_double_mat4x3(
    char const* uniform_name, glm::f64mat4x3 const& value
  ) const noexcept;
  void set_double_mat4x4(
    char const* uniform_name, glm::f64mat4x4 const& value
  ) const noexcept;

 private:
  std::shared_ptr<GLuint> _program_id;
};
} // namespace fre2d