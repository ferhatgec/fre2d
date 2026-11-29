// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <element_buffer.hpp>
#include <error.hpp>

namespace fre2d {
ElementBuffer::ElementBuffer(
  std::vector<GLuint> const& indices, bool initialize
) noexcept
    : _ebo_id{0}, _indices_count{0} {
  if(initialize) {
    this->initialize(indices);
  }
}

ElementBuffer::~ElementBuffer() noexcept {
  if(this->get_ebo_id() != 0) {
    this->unbind();
    glDeleteBuffers(1, &this->_ebo_id);
  }
}

void ElementBuffer::bind() const noexcept {
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->_ebo_id);
}

void ElementBuffer::unbind() const noexcept {
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void ElementBuffer::initialize(std::vector<GLuint> const& indices) noexcept {
  if(this->_ebo_id == 0) {
    glGenBuffers(1, &this->_ebo_id);
  }
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->_ebo_id);
  glBufferData(
    GL_ELEMENT_ARRAY_BUFFER,
    indices.size() * sizeof(GLuint),
    indices.data(),
    GL_STATIC_DRAW
  );
  this->_indices_count = static_cast<GLsizei>(indices.size());
}

[[nodiscard]] GLuint const& ElementBuffer::get_ebo_id() const noexcept {
  return this->_ebo_id;
}

[[nodiscard]] GLsizei const& ElementBuffer::get_indices_count() const noexcept {
  return this->_indices_count;
}
} // namespace fre2d