// MIT License
//
// Copyright (c) 2024 Ferhat Geçdoğan All Rights Reserved.
// Distributed under the terms of the MIT License.
//
#include <error.hpp>
#include <mesh.hpp>

namespace fre2d {
Mesh::Mesh(VertexArray const& vao) noexcept {
  this->_vao = vao;
}

Mesh::Mesh(
  std::vector<Vertex> const& vertices,
  std::vector<GLuint> const& indices,
  Texture const& texture,
  VertexArray const& vao
) noexcept {
  this->_vao = vao;
  this->initialize(vertices, indices, texture);
}

[[nodiscard]] VertexArray const& Mesh::get_vao() const noexcept {
  return this->_vao;
}

[[nodiscard]] VertexBuffer const& Mesh::get_vbo() const noexcept {
  return this->_vbo;
}

[[nodiscard]] ElementBuffer const& Mesh::get_ebo() const noexcept {
  return this->_ebo;
}

[[nodiscard]] std::optional<Texture> const& Mesh::get_texture() const noexcept {
  return this->_texture;
}

[[nodiscard]] std::optional<Texture>& Mesh::get_texture_mutable() noexcept {
  return this->_texture;
}

void Mesh::initialize(
  std::vector<Vertex> const& vertices,
  std::vector<GLuint> const& indices,
  Texture const& texture
) noexcept {
  if(this->get_vao().get_vao_id() == 0) {
    this->_vao.initialize(); // create new vao
  }
  this->_vao.bind();
  this->_vbo.initialize(vertices);
  this->_vbo.bind();
  if(!indices.empty()) {
    this->_ebo.initialize(indices);
    this->_indices = indices;
  }
  this->_vertices = vertices;

  if(texture != Texture::get_default_texture())
    this->_texture = texture;

  // position attribute (x, y)
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
  glEnableVertexAttribArray(0);

  // color attribute (r, g, b, a)
  glVertexAttribPointer(
    1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(2 * sizeof(float))
  );
  glEnableVertexAttribArray(1);

  // texture coordinate attribute (x, y)
  glVertexAttribPointer(
    2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(6 * sizeof(float))
  );
  glEnableVertexAttribArray(2);
}
} // namespace fre2d