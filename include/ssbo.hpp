// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <vector>
#include "gl_header.hpp"

namespace fre2d {
/// OpenGL 4.5 Shader Storage Buffer Object (SSBO).
class SSBO {
 public:
  SSBO() noexcept;

  template <typename T>
  explicit SSBO(GLint binding, std::vector<T> const& buffer) noexcept
      : _ssbo_id{0}, _binding_id{0} {
    this->initialize(binding, buffer);
  }

  ~SSBO() noexcept;

  void bind() const noexcept;
  void unbind() const noexcept;

  [[nodiscard]] GLuint const& get_ssbo_id() const noexcept;

  void empty_initialize(GLint binding) noexcept;

  template <typename T>
  void initialize(GLint binding, std::vector<T> const& buffer) noexcept {
#if !defined(__EMSCRIPTEN__) && !defined(FRE2D_EMSCRIPTEN)
    if(this->_ssbo_id == 0) {
      glGenBuffers(1, &this->_ssbo_id);
    }
    this->bind();
    glBufferData(
      GL_SHADER_STORAGE_BUFFER,
      sizeof(T) * buffer.size(),
      buffer.data(),
      GL_DYNAMIC_DRAW
    );
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding, this->get_ssbo_id());
    this->_binding_id = binding;
    this->unbind();
#else
    (void)binding;
    (void)buffer;
#endif
  }

 private:
  GLuint _ssbo_id;
  GLint _binding_id;
};
} // namespace fre2d
