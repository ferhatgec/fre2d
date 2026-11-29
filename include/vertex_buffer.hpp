// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <array>
#include <vector>
#include "gl_header.hpp"
#include "vertex.hpp"

namespace fre2d {
namespace detail::vertex_buffer {
inline constexpr bool initialize_now{false};
static std::vector<Vertex> const default_vertices{};
inline constexpr std::array<Vertex, 0> default_vertices_array{};
} // namespace detail::vertex_buffer

class VertexBuffer {
 public:
  friend class Label;

  VertexBuffer() noexcept;

  explicit VertexBuffer(std::vector<Vertex> const& vertices) noexcept;

  // 6 is not a magic number; reserved for framebuffer rectangle (6 vertices)
  template <size_t N>
  explicit VertexBuffer(std::array<Vertex, N> const& vertices) noexcept
      : _vbo_id{0} {
    this->initialize<N>(vertices);
  }

  ~VertexBuffer() noexcept;

  void bind() const noexcept;
  void unbind() const noexcept;
  void initialize(std::vector<Vertex> const& vertices) noexcept;

  void empty_initialize(GLsizei size) noexcept;

  template <size_t N>
  void initialize(std::array<Vertex, N> const& vertices) noexcept {
    if(this->_vbo_id == 0) {
      glGenBuffers(1, &this->_vbo_id);
    }
    glBindBuffer(GL_ARRAY_BUFFER, this->_vbo_id);
    // TODO: support different usage flags
    glBufferData(
      GL_ARRAY_BUFFER,
      static_cast<GLsizeiptr>(sizeof(vertices)),
      vertices.data(),
      GL_STATIC_DRAW
    );
  }

  [[nodiscard]] GLuint const& get_vbo_id() const noexcept;

 private:
  GLuint _vbo_id;
};
} // namespace fre2d