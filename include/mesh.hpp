// MIT License
//
// Copyright (c) 2024 Ferhat Geçdoğan All Rights Reserved.
// Distributed under the terms of the MIT License.
//
#pragma once

#include <optional>
#include "element_buffer.hpp"
#include "texture.hpp"
#include "vertex_array.hpp"
#include "vertex_buffer.hpp"

namespace fre2d {
namespace detail::mesh {
// same as empty vao; Mesh will generate new VAO if given VertexArray is
// default_vertex_array; or any VertexArray of ID 0.
static VertexArray const default_vertex_array;
} // namespace detail::mesh

// pass vertices and their relative indices
class Mesh {
 public:
  explicit Mesh(
    VertexArray const& vao = detail::mesh::default_vertex_array
  ) noexcept;
  Mesh(
    std::vector<Vertex> const& vertices,
    std::vector<GLuint> const& indices,
    Texture const& texture = Texture::get_default_texture(),
    VertexArray const& vao = detail::mesh::default_vertex_array
  ) noexcept;

  [[nodiscard]] VertexArray const& get_vao() const noexcept;
  [[nodiscard]] VertexBuffer const& get_vbo() const noexcept;
  [[nodiscard]] ElementBuffer const& get_ebo() const noexcept;
  [[nodiscard]] std::optional<Texture> const& get_texture() const noexcept;

  [[nodiscard]] std::optional<Texture>& get_texture_mutable() noexcept;

  void initialize(
    std::vector<Vertex> const& vertices,
    std::vector<GLuint> const& indices,
    Texture const& texture = Texture::get_default_texture()
  ) noexcept;

 private:
  // unless it's explicitly generated, we do not generate new vao per mesh.
  // but copy it.
  VertexArray _vao;
  VertexBuffer _vbo;
  ElementBuffer _ebo;
  std::vector<Vertex> _vertices;
  std::vector<GLuint> _indices;
  std::optional<Texture> _texture;
};
} // namespace fre2d