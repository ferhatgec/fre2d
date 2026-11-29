// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include "config.hpp"
#include "rectangle.hpp"

namespace fre2d {
namespace detail::circle {
inline constexpr GLfloat default_thickness{1.f};
inline constexpr auto default_vertex =
  fre2d_default_glsl_version fre2d_default_buffer_layouts
  R"(
out vec2 TexCoords;
out vec4 Color;
out vec2 Position;
out vec2 FragPos;
)" fre2d_default_uniforms
  R"(
void main() {
  gl_Position = Projection * View * Model * vec4(attr_Position, 0.f, 1.f);
  /* this will avoid unnecessary if statement for FlipVertically and FlipHorizontally */
)" fre2d_default_tex_coords
  R"(
  Color = attr_Color;
  Position = attr_Position.xy;
  FragPos = vec2(Model * vec4(attr_Position, 0.f, 1.f));
}
)";

inline constexpr auto default_fragment = fre2d_default_glsl_version
  R"(

in vec2 TexCoords;
in vec4 Color;
in vec2 Position;
in vec2 FragPos;

out vec4 FragColor;

/* those uniforms are automatically passed by fre2d */
uniform sampler2D TextureSampler;
uniform bool UseTexture;
uniform float Thickness;
uniform bool AffectedByLight;
)" fre2d_default_lighting_fragment
    fre2d_default_color_func fre2d_default_point_lights_blend_func
  R"(
void main() {
  vec4 default_color = calculate_color(Color, TextureSampler, TexCoords, UseTexture);
  vec2 local_pos = Position * 2.f;
  float distance = 1.f - length(local_pos);
  if(distance < 0.f || distance > Thickness) {
    discard;
  }

  FragColor = mix(
    point_lights_blend_func(
      calculate_ambient_light(global_ambient_light),
      default_color.a,
      TextureSampler,
      TexCoords,
      FragPos
    ),
    vec4(1.f, 1.f, 1.f, 1.f),
    1.f - float(AffectedByLight)
  );
  FragColor *= default_color;
}
)";
} // namespace detail::circle

class Circle : public Rectangle {
 public:
  Circle() noexcept;

  explicit Circle(
    GLsizei width,
    GLsizei height,
    glm::vec2 const& position,
    glm::vec4 const& color,
    GLfloat thickness,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  ~Circle() override = default;

  void initialize_circle(
    GLsizei width,
    GLsizei height,
    glm::vec2 const& position,
    glm::vec4 const& color,
    GLfloat thickness,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void before_draw_custom(
    Shader const& shader, std::unique_ptr<Renderer> const& rnd
  ) noexcept override;

  void before_draw_custom(
    Shader const& shader,
    std::unique_ptr<Camera> const& cam,
    std::unique_ptr<LightManager> const& lm
  ) noexcept override;

  [[nodiscard]] GLfloat const& get_thickness() const noexcept;
  void set_thickness(GLfloat thickness) noexcept;

 protected:
  GLfloat _thickness;
};
} // namespace fre2d