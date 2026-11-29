// MIT License
//
// Copyright (c) 2024 Ferhat Geçdoğan All Rights Reserved.
// Distributed under the terms of the MIT License.
//
#pragma once

#include <glm/glm.hpp>

namespace fre2d {
namespace detail::vertex {
inline constexpr auto default_position = glm::vec2(0.f, 0.f);
inline constexpr auto default_color = glm::vec4(1.f, 1.f, 1.f, 1.f);
inline constexpr auto default_tex_coord = glm::vec2(0.f, 0.f);
} // namespace detail::vertex

// contains no texture coordinates; used for Polygon class to explicitly use
// automatic texture assignation.
class Vertex2 {
 public:
  constexpr Vertex2(
    glm::vec2 const& position = detail::vertex::default_position,
    glm::vec4 const& color = detail::vertex::default_color
  ) noexcept
      : _position{position}, _color{color} {}

  constexpr void set_position(glm::vec2 const& position) noexcept {
    this->_position = position;
  }

  constexpr void set_color(glm::vec4 const& color) noexcept {
    this->_color = color;
  }

  [[nodiscard]] constexpr glm::vec2 const& get_position() const noexcept {
    return this->_position;
  }

  [[nodiscard]] constexpr glm::vec4 const& get_color() const noexcept {
    return this->_color;
  }

 private:
  glm::vec2 _position;
  glm::vec4 _color;
};

class Vertex {
 public:
  constexpr Vertex(
    glm::vec2 const& position = detail::vertex::default_position,
    glm::vec4 const& color = detail::vertex::default_color,
    glm::vec2 const& tex_coord = detail::vertex::default_tex_coord
  ) noexcept
      : _position{position}, _color{color}, _tex_coord{tex_coord} {}

  constexpr Vertex(
    Vertex2 const& vert2,
    glm::vec2 const& tex_coord = detail::vertex::default_tex_coord
  ) noexcept
      : _position{vert2.get_position()},
        _color{vert2.get_color()},
        _tex_coord{tex_coord} {}

  constexpr void set_position(glm::vec2 const& position) noexcept {
    this->_position = position;
  }

  constexpr void set_color(glm::vec4 const& color) noexcept {
    this->_color = color;
  }

  constexpr void set_tex_coord(glm::vec2 const& tex_coord) noexcept {
    this->_tex_coord = tex_coord;
  }

  constexpr void set_vertex2(Vertex2 const& vert2) noexcept {
    this->set_position(vert2.get_position());
    this->set_color(vert2.get_color());
  }

  [[nodiscard]] constexpr glm::vec2 const& get_position() const noexcept {
    return this->_position;
  }

  [[nodiscard]] constexpr glm::vec4 const& get_color() const noexcept {
    return this->_color;
  }

  [[nodiscard]] constexpr glm::vec2 const& get_tex_coord() const noexcept {
    return this->_tex_coord;
  }

 private:
  glm::vec2 _position;
  glm::vec4 _color;
  glm::vec2 _tex_coord;
};

using Vertex3 = Vertex;
} // namespace fre2d