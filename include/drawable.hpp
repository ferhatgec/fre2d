// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <memory>
#include "light_manager.hpp"
#include "mesh.hpp"
#include "shader.hpp"

namespace fre2d {

class Renderer;

namespace detail::drawable {
static constexpr glm::vec2 default_position{0.f, 0.f};
static constexpr GLfloat default_rotation_radians{0.f};
static constexpr glm::vec3 default_scale{1.f, 1.f, 1.f};
static constexpr glm::vec4 default_color{1.f, 1.f, 1.f, 1.f};
static constexpr bool default_flip_vertically{false};
static constexpr bool default_flip_horizontally{false};
static constexpr bool default_ignore_zoom{false};
static constexpr bool default_affected_by_light{true};
} // namespace detail::drawable

class Camera;
class Drawable {
 public:
  Drawable() noexcept;

  explicit Drawable(
    glm::vec3 const& scale,
    glm::vec2 const& position = detail::drawable::default_position,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_vertically
  ) noexcept;

  virtual ~Drawable() = default;

  /// rotate counter-clockwise winding
  void set_position(glm::vec2 const& position) noexcept;
  void set_rotation(GLfloat rotation_rads) noexcept;
  void set_scale(glm::vec3 const& scale) noexcept;
  void set_flip_vertically(bool flip_vertically) noexcept;
  void set_flip_horizontally(bool flip_horizontally) noexcept;
  void set_affected_by_light(bool affected_by_light) noexcept;

  [[nodiscard]] glm::vec2 const& get_position() const noexcept;
  [[nodiscard]] glm::vec3 const& get_scale() const noexcept;
  [[nodiscard]] GLfloat const& get_rotation() const noexcept;
  [[nodiscard]] Mesh const& get_mesh() const noexcept;

  [[nodiscard]] glm::vec2& get_position_mutable() noexcept;
  [[nodiscard]] glm::vec3& get_scale_mutable() noexcept;
  [[nodiscard]] GLfloat& get_rotation_mutable() noexcept;
  [[nodiscard]] Mesh& get_mesh_mutable() noexcept;

  [[nodiscard]] bool const& get_flip_vertically() const noexcept;
  [[nodiscard]] bool const& get_flip_horizontally() const noexcept;
  [[nodiscard]] glm::mat4 const& get_model_matrix() noexcept;
  [[nodiscard]] static glm::mat4 get_model_matrix_custom(
    glm::vec3 const& scale,
    glm::vec2 const& position = detail::drawable::default_position,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians
  ) noexcept;
  [[nodiscard]] bool const& get_affected_by_light() const noexcept;

  [[nodiscard]] bool const& is_matrix_update_required() const noexcept;

  void initialize_drawable(
    glm::vec3 const& scale,
    glm::vec2 const& position = detail::drawable::default_position,
    GLfloat rotation_rads = detail::drawable::default_rotation_radians,
    bool flip_vertically = detail::drawable::default_flip_vertically,
    bool flip_horizontally = detail::drawable::default_flip_vertically
  ) noexcept;

  void set_ignore_zoom(bool ignore_zoom) noexcept;
  [[nodiscard]] bool get_ignore_zoom() const noexcept;

  void set_tint_color(glm::vec4 const& tint) noexcept {
    this->_tint_color = tint;
  }
  [[nodiscard]] glm::vec4 const& get_tint_color() const noexcept {
    return this->_tint_color;
  }

  virtual void draw(
    Shader const& shader, std::unique_ptr<Renderer> const& rnd
  ) noexcept = 0;
  virtual void before_draw(
    Shader const& shader, std::unique_ptr<Renderer> const& rnd
  ) noexcept; // set uniforms, including camera matrices
  virtual void before_draw_custom(
    Shader const& shader, std::unique_ptr<Renderer> const& rnd
  ) noexcept;

  virtual void draw(
    Shader const& shader,
    std::unique_ptr<Camera> const& cam,
    std::unique_ptr<LightManager> const& lm
  ) noexcept = 0;
  virtual void before_draw(
    Shader const& shader,
    std::unique_ptr<Camera> const& cam,
    std::unique_ptr<LightManager> const& lm
  ) noexcept; // set uniforms, including camera matrices
  virtual void before_draw_custom(
    Shader const& shader,
    std::unique_ptr<Camera> const& cam,
    std::unique_ptr<LightManager> const& lm
  ) noexcept;

 protected:
  glm::vec2 _position;
  glm::vec3 _scale; // normally in 2D space you don't need z dimension but i
                    // added it anyway.
  GLfloat _rotation_rads;
  Mesh _mesh;
  glm::mat4 _model;
  glm::vec2 _relative_pos;
  bool _model_matrix_update_required;
  bool _flip_vertically, _flip_horizontally;
  bool _ignore_zoom;
  bool _affected_by_light;
  glm::vec4 _tint_color{1.f, 1.f, 1.f, 1.f};
};
} // namespace fre2d