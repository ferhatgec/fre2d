// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include "gl_header.hpp"

namespace fre2d {
namespace detail::renderbuffer {
static constexpr GLuint default_internal_format{GL_DEPTH24_STENCIL8};
static constexpr GLuint default_attachment{GL_DEPTH_STENCIL_ATTACHMENT};
} // namespace detail::renderbuffer

class Framebuffer;
class Renderbuffer {
 public:
  Renderbuffer() = default; // then use initialize()
  explicit Renderbuffer(
    GLsizei width,
    GLsizei height,
    GLuint internal_format = detail::renderbuffer::default_internal_format,
    GLuint attachment = detail::renderbuffer::default_attachment
  ) noexcept;
  ~Renderbuffer() noexcept;

  void initialize(
    GLsizei width,
    GLsizei height,
    GLuint internal_format = detail::renderbuffer::default_internal_format,
    GLuint attachment = detail::renderbuffer::default_attachment
  ) noexcept;
  void bind() const noexcept;
  void unbind() const noexcept;
  void attach(
    Framebuffer const& fb,
    GLuint attachment = detail::renderbuffer::default_attachment
  ) const noexcept;

  [[nodiscard]] GLuint const& get_rbo_id() const noexcept;

 private:
  GLuint _rbo_id{0};
  GLsizei _width{0};
  GLsizei _height{0};
  GLuint _internal_format{detail::renderbuffer::default_internal_format};
  GLuint _attachment{detail::renderbuffer::default_attachment};
};
} // namespace fre2d