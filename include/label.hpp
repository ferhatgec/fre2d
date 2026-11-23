// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include "font.hpp"
#include "drawable.hpp"
#include <string>
#include <variant>
#include <vector>

namespace fre2d {
enum class LabelAlign : std::uint8_t {
  Left,
  Center,
  Right
};

namespace detail::label {
static constexpr std::array default_colors {
  drawable::default_color,
  drawable::default_color,
  drawable::default_color,
  drawable::default_color,
  drawable::default_color,
  drawable::default_color
};

static constexpr auto default_vertex =
fre2d_default_glsl_version
fre2d_default_buffer_layouts
R"(
out vec4 attr_TextColor;
out vec2 TexCoords;
out vec2 FragPos;
)"
fre2d_default_uniforms
R"(
void main() {
  gl_Position = Projection * View * Model * vec4(attr_Position, 0.0, 1.0);
  FragPos = vec2(Model * vec4(attr_Position, 0.0, 1.0));
)"
  fre2d_default_tex_coords
R"(
  attr_TextColor = attr_Color;
}
)";

static constexpr auto default_fragment =
fre2d_default_glsl_version
R"(

in vec4 attr_TextColor;
in vec2 TexCoords;
in vec2 FragPos;

/* this over gl_FragColor gives us flexibility of manipulating it easily */
out vec4 Color;

uniform sampler2D Text;
uniform vec4 TextColor;
uniform bool AffectedByLight;
)"
fre2d_default_lighting_fragment
fre2d_default_point_lights_blend_func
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
} // namespace fer2d::detail::label

class Label : public Drawable {
public:
  Label() noexcept = default;
  Label(
    const Font& font,
    const char* text,
    const glm::vec2& position,
    const glm::vec4& color = detail::drawable::default_color,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;
  Label(
    const Font& font,
    const char* text,
    const glm::vec2& position,
    const std::array<glm::vec4, 6>& colors,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;
  ~Label() override;

  void initialize_label(
    const Font& font,
    const char* text,
    const glm::vec2& position,
    const glm::vec4& color = detail::drawable::default_color,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void initialize_label(
    const Font& font,
    const char* text,
    const glm::vec2& position,
    const std::array<glm::vec4, 6>& colors = detail::label::default_colors,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void draw(const Shader &shader, const std::unique_ptr<Renderer>& rnd) noexcept override;
  void before_draw(const Shader& shader, const std::unique_ptr<Renderer>& rnd) noexcept override;

  void draw(
      const Shader &shader,
      const std::unique_ptr<Camera>& cam,
      const std::unique_ptr<LightManager>& lm
  ) noexcept override;

  void before_draw(
      const Shader& shader,
      const std::unique_ptr<Camera>& cam,
      const std::unique_ptr<LightManager>& lm
  ) noexcept override;

  void set_text(const std::string& text) noexcept;
  void set_color(const glm::vec4& color) noexcept;
  void set_align(LabelAlign align) noexcept;

  [[nodiscard]] LabelAlign get_align() const noexcept { return this->_align; }
  [[nodiscard]] GLfloat get_bbox_width() const noexcept { return this->_bbox_w; }
  [[nodiscard]] GLfloat get_bbox_height() const noexcept { return this->_bbox_h; }
  [[nodiscard]] const std::string& get_current_text() const noexcept;
private:
  void _recompute_layout() noexcept;
  void _initialize_fields_other_than_color(
    const Font& font,
    const char* text,
    const glm::vec2& position,
    GLfloat rotation_rads,
    bool flip_vertically,
    bool flip_horizontally
  ) noexcept;

  Font _font;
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