// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <concepts>
#include "gl_header.hpp"
#include "renderbuffer.hpp"
#include "shader.hpp"
#include "texture.hpp"
#include "vertex_array.hpp"
#include "vertex_buffer.hpp"

namespace fre2d {
namespace detail::framebuffer {
inline constexpr auto default_vertex =
  fre2d_default_glsl_version fre2d_default_buffer_layouts
  R"(
out vec2 TexCoords;
out vec4 Color;
void main() {
  gl_Position = vec4(attr_Position, 0.0, 1.0);
  TexCoords = attr_TexCoords;
  Color = attr_Color;
}
)";

inline constexpr auto default_fragment = fre2d_default_glsl_version
  R"(
in vec2 TexCoords;
in vec4 Color;
out vec4 FragColor;
uniform sampler2D ScreenTexture;
void main() {
  FragColor = texture(ScreenTexture, TexCoords) * Color;
})";

inline constexpr std::array<Vertex, 6> framebuffer_vertices{
  Vertex{{-1.0f, 1.0f}, detail::vertex::default_color, {0.f, 1.f}},
  Vertex{{-1.0f, -1.0f}, detail::vertex::default_color, {0.f, 0.f}},
  Vertex{{1.0f, -1.0f}, detail::vertex::default_color, {1.f, 0.f}},
  Vertex{{-1.0f, 1.0f}, detail::vertex::default_color, {0.f, 1.f}},
  Vertex{{1.0f, -1.0f}, detail::vertex::default_color, {1.f, 0.f}},
  Vertex{{1.0f, 1.0f}, detail::vertex::default_color, {1.f, 1.f}}};
} // namespace detail::framebuffer

struct AdditionalTexturesInfo {
  GLint sampler_id;
  char const* name;
  Texture texture;
};

using AdditionalTextures = std::vector<AdditionalTexturesInfo>;

// TODO: support multisampling for antialiasing.
class Framebuffer {
 public:
  Framebuffer(); // then use initialize().
  explicit Framebuffer(
    GLsizei width,
    GLsizei height,
    bool use_default = false,
    char const* default_vertex_shader = detail::framebuffer::default_vertex,
    char const* default_fragment_shader = detail::framebuffer::default_fragment
  ) noexcept;
  ~Framebuffer() noexcept;

  // binds current framebuffer (can be default framebuffer) and resize with
  // current size.
  void bind() noexcept;

  void initialize(
    GLsizei width,
    GLsizei height,
    bool use_default = false,
    char const* default_vertex_shader = detail::framebuffer::default_vertex,
    char const* default_fragment_shader = detail::framebuffer::default_fragment,
    AdditionalTextures const& additional_textures = {}
  ) noexcept;

  // unbinds current framebuffer to default one.
  void unbind() noexcept;
  void clear() const noexcept;

  // to render custom framebuffer,
  // default framebuffer will just set counter to 0.
  void render_texture() noexcept;

  void resize(
    GLsizei width, GLsizei height
  ) noexcept; // use this everytime to resize your framebuffer
              // (including default framebuffer. resize() will call glViewport
              // directly)

  [[nodiscard]] GLuint const& get_fbo_id() const noexcept;
  [[nodiscard]] bool is_complete() const noexcept;

  [[nodiscard]] GLsizei const& get_width() const noexcept;
  [[nodiscard]] GLsizei const& get_height() const noexcept;

  [[nodiscard]] Texture const& get_color_buffer() const noexcept;
  [[nodiscard]] Renderbuffer const&
  get_depth_and_stencil_renderbuffer() const noexcept;

  [[nodiscard]] VertexArray const& get_framebuffer_vao() const noexcept;
  [[nodiscard]] VertexBuffer const& get_framebuffer_vbo() const noexcept;
  [[nodiscard]] Shader const& get_framebuffer_shader() const noexcept;

  void set_additional_textures(
    AdditionalTextures const& additional_textures
  ) noexcept;
  [[nodiscard]] AdditionalTextures const&
  get_additional_textures() const noexcept;

  template <typename Callable, typename... Args>
    requires std::invocable<Callable, Args...>
  void call(Callable&& fn, Args&&... args) noexcept {
    this->bind();
    fn(std::forward<Args>(args)...);
    this->unbind();
  }

  void clear_color(
    GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha
  ) noexcept;
  static void clear_color_force(
    GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha
  ) noexcept;

 private:
  Texture _color_buffer;
  Renderbuffer _depth_and_stencil_rb;
  Shader _shader;
  VertexArray _fb_vao;
  VertexBuffer _fb_vbo;
  GLuint _fbo_id;
  GLsizei _width;
  GLsizei _height;

  AdditionalTextures _additional_textures;

  bool _first_time;
  bool _clear_called;
};
} // namespace fre2d