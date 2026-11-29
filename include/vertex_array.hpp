// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include "gl_header.hpp"

namespace fre2d {
class ElementBuffer;
}
namespace fre2d {
class VertexBuffer;
}
namespace fre2d {
namespace detail::vertex_array {
inline constexpr bool initialize_now{false};
} // namespace detail::vertex_array

class VertexArray {
 public:
  friend class Label;

  explicit VertexArray(
    bool initialize = detail::vertex_array::initialize_now
  ) noexcept;
  ~VertexArray() noexcept;

  void bind() const noexcept;
  void unbind() const noexcept;
  void initialize() noexcept;

  [[nodiscard]] GLuint const& get_vao_id() const noexcept;

 private:
  GLuint _vao_id;
};
} // namespace fre2d