// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <ssbo.hpp>

namespace fre2d {
SSBO::SSBO() noexcept : _ssbo_id{0}, _binding_id{0} {}

SSBO::~SSBO() noexcept {
  if(this->get_ssbo_id() != 0) {
    glDeleteBuffers(1, &this->_ssbo_id);
  }
}

void SSBO::bind() const noexcept {
#if !defined(__EMSCRIPTEN__) && !defined(FRE2D_EMSCRIPTEN)
  glBindBuffer(GL_SHADER_STORAGE_BUFFER, this->get_ssbo_id());
  if(this->get_ssbo_id() != 0) {
    glBindBufferBase(
      GL_SHADER_STORAGE_BUFFER, this->_binding_id, this->get_ssbo_id()
    );
  }
#endif
}

void SSBO::unbind() const noexcept {
#if !defined(__EMSCRIPTEN__) && !defined(FRE2D_EMSCRIPTEN)
  glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
#endif
}

[[nodiscard]] GLuint const& SSBO::get_ssbo_id() const noexcept {
  return this->_ssbo_id;
}

void SSBO::empty_initialize(GLint binding) noexcept {
#if !defined(__EMSCRIPTEN__) && !defined(FRE2D_EMSCRIPTEN)
  if(this->_ssbo_id == 0) {
    glGenBuffers(1, &this->_ssbo_id);
  }
  this->bind();
  glBufferData(GL_SHADER_STORAGE_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding, this->get_ssbo_id());
  this->_binding_id = binding;
  this->unbind();
#else
  (void)binding;
#endif
}
} // namespace fre2d
