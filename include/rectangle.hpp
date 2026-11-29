// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <array>
#include <memory>
#include "drawable.hpp"

namespace fre2d {
class Rectangle : public Drawable {
 public:
  Rectangle() noexcept;

  explicit Rectangle(
    GLsizei width,
    GLsizei height,
    glm::vec2 const& position,
    std::array<glm::vec4, 4> const& color,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  explicit Rectangle(
    GLsizei width,
    GLsizei height,
    glm::vec2 const& position,
    glm::vec4 const& color,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  ~Rectangle() override = default;

  void initialize_rectangle(
    GLsizei width,
    GLsizei height,
    glm::vec2 const& position,
    std::array<glm::vec4, 4> const& color,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void initialize_rectangle(
    GLsizei width,
    GLsizei height,
    glm::vec2 const& position,
    glm::vec4 const& color,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void set_uv_rect(
    GLfloat u0, GLfloat v_bottom, GLfloat u1, GLfloat v_top
  ) noexcept;

  void draw(
    Shader const& shader, std::unique_ptr<Renderer> const& rnd
  ) noexcept override;
  void draw(
    Shader const& shader,
    std::unique_ptr<Camera> const& cam,
    std::unique_ptr<LightManager> const& lm
  ) noexcept override;

 private:
  std::vector<Vertex> _vertices;
};
} // namespace fre2d