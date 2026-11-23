// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include "drawable.hpp"
#include "gl_header.hpp"

namespace fre2d {
class Polygon : public Drawable {
 public:
  Polygon() noexcept = default;
  // specify width and height, then it will automatically apply scale to
  // vertices, so that would make changing size relatively easy. alternatively
  // you can store width, height; then apply them to your vertices and pass by
  // Polygon(vertices, position).
  explicit Polygon(
    GLsizei width,
    GLsizei height,
    std::vector<Vertex> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  );

  explicit Polygon(
    GLsizei width,
    GLsizei height,
    std::vector<Vertex2> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  );

  // width and height is 1, so your vertices have to use pixel coordinates.
  explicit Polygon(
    std::vector<Vertex> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  );

  explicit Polygon(
    std::vector<Vertex2> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  );

  ~Polygon() override = default;

  void initialize_polygon(
    GLsizei width,
    GLsizei height,
    std::vector<Vertex> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void initialize_polygon(
    GLsizei width,
    GLsizei height,
    std::vector<Vertex2> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void initialize_polygon(
    std::vector<Vertex> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
  ) noexcept;

  void initialize_polygon(
    std::vector<Vertex2> const& vertices,
    glm::vec2 const& position,
    Texture const& texture = Texture::get_default_texture(),
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_horizontally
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
  [[nodiscard]] static std::vector<Vertex> _apply_tex_coords(
    std::vector<Vertex2> const& vertices
  ) noexcept;

  [[nodiscard]] static std::tuple<GLfloat, GLfloat, GLfloat, GLfloat> _get_aabb(
    std::vector<Vertex2> const& vertices
  ) noexcept;

  std::size_t _count;
};
} // namespace fre2d