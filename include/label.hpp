// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <string>
#include <variant>
#include <vector>
#include "drawable.hpp"
#include "font.hpp"

namespace fre2d {
enum class LabelAlign : std::uint8_t { Left, Center, Right };

namespace detail::label {
inline constexpr std::array default_colors{drawable::default_color,
                                           drawable::default_color,
                                           drawable::default_color,
                                           drawable::default_color,
                                           drawable::default_color,
                                           drawable::default_color};

inline constexpr auto default_vertex =
  fre2d_default_glsl_version fre2d_default_buffer_layouts
  R"(
out vec4 attr_TextColor;
out vec2 TexCoords;
out vec2 FragPos;
)" fre2d_default_uniforms
  R"(
void main() {
  gl_Position = Projection * View * Model * vec4(attr_Position, 0.0, 1.0);
  FragPos = vec2(Model * vec4(attr_Position, 0.0, 1.0));
)" fre2d_default_tex_coords
  R"(
  attr_TextColor = attr_Color;
}
)";

inline constexpr auto default_fragment = fre2d_default_glsl_version
  R"(

in vec4 attr_TextColor;
in vec2 TexCoords;
in vec2 FragPos;

/* this over gl_FragColor gives us flexibility of manipulating it easily */
out vec4 Color;

uniform sampler2D Text;
uniform vec4 TextColor;
uniform bool AffectedByLight;
)" fre2d_default_lighting_fragment fre2d_default_point_lights_blend_func
  R"(
void main() {
  vec4 sampled = vec4(1.0, 1.0, 1.0, texture(Text, TexCoords).r);
  Color = mix(
    point_lights_blend_func(
      calculate_ambient_light(global_ambient_light),
      sampled.a,
      Text,
      TexCoords,
      FragPos
    ),
    vec4(1.0, 1.0, 1.0, 1.0),
    1.0 - float(AffectedByLight)
  );
  Color *= TextColor * attr_TextColor * sampled;
}
)";
} // namespace detail::label

class Label : public Drawable {
 public:
  Label() noexcept = default;
  Label(
    Font const& font,
    char const* text,
    glm::vec2 const& position,
    glm::vec4 const& color = detail::drawable::default_color,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;
  Label(
    Font const& font,
    char const* text,
    glm::vec2 const& position,
    std::array<glm::vec4, 6> const& colors,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;
  ~Label() override;

  void initialize_label(
    Font const& font,
    char const* text,
    glm::vec2 const& position,
    glm::vec4 const& color = detail::drawable::default_color,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void initialize_label(
    Font const& font,
    char const* text,
    glm::vec2 const& position,
    std::array<glm::vec4, 6> const& colors = detail::label::default_colors,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void draw(
    Shader const& shader, std::unique_ptr<Renderer> const& rnd
  ) noexcept override;
  void before_draw(
    Shader const& shader, std::unique_ptr<Renderer> const& rnd
  ) noexcept override;

  void draw(
    Shader const& shader,
    std::unique_ptr<Camera> const& cam,
    std::unique_ptr<LightManager> const& lm
  ) noexcept override;

  void before_draw(
    Shader const& shader,
    std::unique_ptr<Camera> const& cam,
    std::unique_ptr<LightManager> const& lm
  ) noexcept override;

  void set_text(std::string const& text) noexcept;
  void set_color(glm::vec4 const& color) noexcept;
  void set_align(LabelAlign align) noexcept;
  void set_fallback_font(Font const* fallback) noexcept;

  [[nodiscard]] LabelAlign get_align() const noexcept { return this->_align; }
  [[nodiscard]] GLfloat get_bbox_width() const noexcept {
    return this->_bbox_w;
  }
  [[nodiscard]] GLfloat get_bbox_height() const noexcept {
    return this->_bbox_h;
  }
  [[nodiscard]] std::string const& get_current_text() const noexcept;

 private:
  void _recompute_layout() noexcept;
  void _initialize_fields_other_than_color(
    Font const& font,
    char const* text,
    glm::vec2 const& position,
    GLfloat rotation_rads,
    bool flip_vertically,
    bool flip_horizontally
  ) noexcept;

  Font _font;
  Font const* _fallback_font{nullptr};
  VertexArray _vao;
  VertexBuffer _vbo;
  std::string _text;
  std::vector<GLfloat> _line_widths;
  LabelAlign _align{LabelAlign::Center};

  GLfloat _bbox_w{0.f};
  GLfloat _bbox_h{0.f};

  std::variant<std::array<glm::vec4, 6>, glm::vec4> _colors;
};
} // namespace fre2d