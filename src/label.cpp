// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <camera.hpp>
#include <chrono>
#include <glm/gtc/matrix_transform.hpp>
#include <label.hpp>

#include <renderer.hpp>
#include "../include/helper_funcs.hpp"

namespace fre2d {
namespace {
[[nodiscard]] char32_t decode_utf8_cp(
  std::string const& s, std::size_t& idx
) noexcept {
  auto const b0 = static_cast<unsigned char>(s[idx]);
  if(b0 < 0x80u) {
    ++idx;
    return static_cast<char32_t>(b0);
  }
  if((b0 & 0xE0u) == 0xC0u && idx + 1 < s.size()) {
    auto const b1 = static_cast<unsigned char>(s[idx + 1]);
    if((b1 & 0xC0u) == 0x80u) {
      idx += 2;
      return static_cast<char32_t>(((b0 & 0x1Fu) << 6) | (b1 & 0x3Fu));
    }
  } else if((b0 & 0xF0u) == 0xE0u && idx + 2 < s.size()) {
    auto const b1 = static_cast<unsigned char>(s[idx + 1]);
    auto const b2 = static_cast<unsigned char>(s[idx + 2]);
    if((b1 & 0xC0u) == 0x80u && (b2 & 0xC0u) == 0x80u) {
      idx += 3;
      return static_cast<char32_t>(
        ((b0 & 0x0Fu) << 12) | ((b1 & 0x3Fu) << 6) | (b2 & 0x3Fu)
      );
    }
  } else if((b0 & 0xF8u) == 0xF0u && idx + 3 < s.size()) {
    auto const b1 = static_cast<unsigned char>(s[idx + 1]);
    auto const b2 = static_cast<unsigned char>(s[idx + 2]);
    auto const b3 = static_cast<unsigned char>(s[idx + 3]);
    if(
      (b1 & 0xC0u) == 0x80u && (b2 & 0xC0u) == 0x80u && (b3 & 0xC0u) == 0x80u
    ) {
      idx += 4;
      return static_cast<char32_t>(
        ((b0 & 0x07u) << 18) | ((b1 & 0x3Fu) << 12) | ((b2 & 0x3Fu) << 6) |
        (b3 & 0x3Fu)
      );
    }
  }
  ++idx;
  return static_cast<char32_t>(b0);
}
} // namespace

Label::Label(
  Font const& font,
  char const* text,
  glm::vec2 const& position,
  glm::vec4 const& color,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->initialize_label(
    font,
    text,
    position,
    color,
    rotation_rads,
    flip_vertically,
    flip_horizontally
  );
}

Label::Label(
  Font const& font,
  char const* text,
  glm::vec2 const& position,
  std::array<glm::vec4, 6> const& colors,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->initialize_label(
    font,
    text,
    position,
    colors,
    rotation_rads,
    flip_vertically,
    flip_horizontally
  );
}

Label::~Label() {}

void Label::initialize_label(
  Font const& font,
  char const* text,
  glm::vec2 const& position,
  glm::vec4 const& color,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->_colors =
    std::array<glm::vec4, 6>{color, color, color, color, color, color};
  this->_initialize_fields_other_than_color(
    font, text, position, rotation_rads, flip_vertically, flip_horizontally
  );
}

void Label::initialize_label(
  Font const& font,
  char const* text,
  glm::vec2 const& position,
  std::array<glm::vec4, 6> const& colors,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->_colors = colors;
  this->_initialize_fields_other_than_color(
    font, text, position, rotation_rads, flip_vertically, flip_horizontally
  );
}

// TODO: actually it's pretty straightforward to use Mesh class here.
// since we utilize both VertexArray and VertexBuffer.
void Label::draw(
  Shader const& shader, std::unique_ptr<Renderer> const& rnd
) noexcept {
  this->draw(shader, rnd->get_camera(), rnd->get_light_manager());
}

void Label::before_draw(
  Shader const& shader, std::unique_ptr<Renderer> const& rnd
) noexcept {
  this->before_draw(shader, rnd->get_camera(), rnd->get_light_manager());
}

void Label::draw(
  Shader const& shader,
  std::unique_ptr<Camera> const& cam,
  std::unique_ptr<LightManager> const& lm
) noexcept {
  if(this->_text.empty()) {
    return;
  }
  GLfloat const line_step =
    std::max(8.f, static_cast<GLfloat>(this->_font.get_font_size()) * 1.22f);
  auto line_start_x = [&](std::size_t line_idx) noexcept -> GLfloat {
    GLfloat const lw =
      line_idx < this->_line_widths.size() ? this->_line_widths[line_idx] : 0.f;
    if(this->_align == LabelAlign::Left) {
      return this->_position.x;
    }
    if(this->_align == LabelAlign::Right) {
      return this->_position.x + (this->_bbox_w - lw);
    }
    return this->_position.x + (this->_bbox_w - lw) * 0.5f;
  };
  std::size_t line_idx = 0;
  glm::vec2 pos{line_start_x(0), this->_position.y};
  this->before_draw(shader, cam, lm);
  glActiveTexture(GL_TEXTURE0);
  for(std::size_t i = 0; i < this->_text.size();) {
    char32_t const cp = decode_utf8_cp(this->_text, i);
    if(cp == U'\r') {
      continue;
    }
    if(cp == U'\n') {
      ++line_idx;
      pos.x = line_start_x(line_idx);
      pos.y = this->_position.y - static_cast<GLfloat>(line_idx) * line_step;
      continue;
    }
    const Font* used_font = &this->_font;
    auto const* ch_ptr = this->_font.get_glyph(cp);
    if (!ch_ptr && this->_fallback_font) {
      ch_ptr = this->_fallback_font->get_glyph(cp);
      if (ch_ptr) {
        used_font = this->_fallback_font;
      }
    }
    if(!ch_ptr) {
      continue;
    }
    const float gscale =
      (used_font != &this->_font && used_font->get_font_size() > 0 && this->_font.get_font_size() > 0)
        ? (static_cast<float>(this->_font.get_font_size()) / static_cast<float>(used_font->get_font_size()))
        : 1.0f;
    auto const& character = *ch_ptr;
    if(character.size.x > 0 && character.size.y > 0) {
      float xpos = pos.x + static_cast<float>(character.bearing.x) * gscale;
      float ypos = pos.y - static_cast<float>(character.size.y - character.bearing.y) * gscale;
      const auto w = static_cast<float>(character.size.x) * gscale;
      const auto h = static_cast<float>(character.size.y) * gscale;
      std::array<Vertex, 6> vertices;

      if(this->_colors.index() == 1) {
        auto const& color = std::get<1>(this->_colors);
        vertices = {Vertex{{xpos, ypos + h}, color, {0.0f, 0.0f}},
                    Vertex{{xpos, ypos}, color, {0.0f, 1.0f}},
                    Vertex{{xpos + w, ypos}, color, {1.0f, 1.0f}},
                    Vertex{{xpos, ypos + h}, color, {0.0f, 0.0f}},
                    Vertex{{xpos + w, ypos}, color, {1.0f, 1.0f}},
                    Vertex{{xpos + w, ypos + h}, color, {1.0f, 0.0f}}};
      } else {
        auto const& colors = std::get<0>(this->_colors);
        vertices = {Vertex{{xpos, ypos + h}, colors[0], {0.0f, 0.0f}},
                    Vertex{{xpos, ypos}, colors[1], {0.0f, 1.0f}},
                    Vertex{{xpos + w, ypos}, colors[2], {1.0f, 1.0f}},
                    Vertex{{xpos, ypos + h}, colors[3], {0.0f, 0.0f}},
                    Vertex{{xpos + w, ypos}, colors[4], {1.0f, 1.0f}},
                    Vertex{{xpos + w, ypos + h}, colors[5], {1.0f, 0.0f}}};
      }
      character.texture.bind();
      this->_vbo.bind();
      glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(Vertex) * 6, vertices.data());
      glDrawArrays(GL_TRIANGLES, 0, 6);
    }

    pos.x += static_cast<GLfloat>(character.advance >> 6) * gscale;
  }
}

void Label::before_draw(
  Shader const& shader,
  std::unique_ptr<Camera> const& cam,
  std::unique_ptr<LightManager> const& lm
) noexcept {
  this->_vao.bind();
  shader.use();
  glm::mat4 model = this->get_model_matrix();
  if(this->get_ignore_zoom()) {
    GLfloat const z = cam->get_zoom_factor();
    if(z > std::numeric_limits<GLfloat>::epsilon()) {
      glm::vec3 const anchor{
        this->_position.x, this->_position.y + this->_relative_pos.y, 0.f};
      GLfloat const inv_z = 1.f / z;
      model = glm::translate(glm::mat4(1.f), anchor) *
              glm::scale(glm::mat4(1.f), glm::vec3(inv_z, inv_z, 1.f)) *
              glm::translate(glm::mat4(1.f), -anchor) * model;
    }
  }
  shader.set_float_mat4x4("Model", model);
  shader.set_float_mat4x4("View", cam->get_view_matrix());
  shader.set_float_mat4x4("Projection", cam->get_projection_matrix());
  shader.set_bool("FlipVertically", this->_flip_vertically);
  shader.set_bool("FlipHorizontally", this->_flip_horizontally);
  shader.set_bool("AffectedByLight", this->_affected_by_light);
  lm->bind();
  lm->update_buffers();
  shader.set_float_vec4(
    "global_ambient_light.color", lm->get_ambient_light().get_color()
  );

  // no different color per vertex
  if(this->_colors.index() == 1) {
    shader.set_float_vec4("TextColor", std::get<1>(this->_colors));
  } else { // different color per vertex, so we use transparent color.
    shader.set_float_vec4(
      "TextColor", detail::drawable::default_color /* this won't change
                                                      multiplication result */
    );
  }
}

void Label::_recompute_layout() noexcept {
  this->_line_widths.clear();
  this->_bbox_w = 0.f;
  this->_bbox_h = 0.f;
  GLfloat cur_w = 0.f;
  std::size_t lines = 1;
  GLfloat first_line_h = 0.f;
  for(std::size_t i = 0; i < this->_text.size();) {
    char32_t const cp = decode_utf8_cp(this->_text, i);
    if(cp == U'\r') {
      continue;
    }
    if(cp == U'\n') {
      this->_line_widths.push_back(cur_w);
      this->_bbox_w = std::max(this->_bbox_w, cur_w);
      cur_w = 0.f;
      ++lines;
      continue;
    }
    const Font* used_font = &this->_font;
    const auto* g = this->_font.get_glyph(cp);
    if (!g && this->_fallback_font) {
      g = this->_fallback_font->get_glyph(cp);
      if (g) {
        used_font = this->_fallback_font;
      }
    }
    if (g) {
      const float gscale =
        (used_font != &this->_font && used_font->get_font_size() > 0 && this->_font.get_font_size() > 0)
          ? (static_cast<float>(this->_font.get_font_size()) / static_cast<float>(used_font->get_font_size()))
          : 1.0f;
      cur_w += static_cast<GLfloat>(g->advance >> 6) * gscale;
      first_line_h = std::max(first_line_h, static_cast<GLfloat>(g->bearing.y) * gscale);
    }
  }
  this->_line_widths.push_back(cur_w);
  this->_bbox_w = std::max(this->_bbox_w, cur_w);
  GLfloat const line_step =
    std::max(8.f, static_cast<GLfloat>(this->_font.get_font_size()) * 1.22f);
  this->_bbox_h = first_line_h +
                  static_cast<GLfloat>(lines > 1 ? (lines - 1) : 0) * line_step;
  if(this->_align == LabelAlign::Left) {
    this->_relative_pos = glm::vec2{0.f, this->_bbox_h * 0.5f};
  } else if(this->_align == LabelAlign::Right) {
    this->_relative_pos = glm::vec2{this->_bbox_w, this->_bbox_h * 0.5f};
  } else {
    this->_relative_pos = glm::vec2{this->_bbox_w * 0.5f, this->_bbox_h * 0.5f};
  }
  this->_model_matrix_update_required = true;
}

void Label::set_text(std::string const& text) noexcept {
  this->_text = text;
  this->_recompute_layout();
}

void Label::set_align(LabelAlign align) noexcept {
  if(this->_align == align) {
    return;
  }
  this->_align = align;
  this->_recompute_layout();
}

void Label::set_fallback_font(const Font* fallback) noexcept {
  if (this->_fallback_font == fallback) {
    return;
  }
  this->_fallback_font = fallback;
  this->_recompute_layout();
}

void Label::set_color(glm::vec4 const& color) noexcept {
  this->_colors = color;
}

[[nodiscard]] std::string const& Label::get_current_text() const noexcept {
  return this->_text;
}

void Label::_initialize_fields_other_than_color(
  Font const& font,
  char const* text,
  glm::vec2 const& position,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->_scale = {1.f, 1.f, 0.f};
  this->_font = font;
  this->_position = position;
  this->_rotation_rads = rotation_rads;
  this->_flip_vertically = flip_vertically;
  this->_flip_horizontally = flip_horizontally;
  this->set_text(text ? text : "");

  if(this->_vao.get_vao_id() == 0)
    this->_vao.initialize();

  this->_vao.bind();

  if(this->_vbo.get_vbo_id() == 0)
    this->_vbo.empty_initialize(sizeof(Vertex) * 6);

  this->_vbo.bind();

  // position attribute
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

  // color attribute
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(
    1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(2 * sizeof(float))
  );

  // texture coordinate attribute
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(
    2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(6 * sizeof(float))
  );
  this->_vbo.unbind();
  this->_vao.unbind();
}
} // namespace fre2d