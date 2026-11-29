// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <glm/glm.hpp>
#include "gl_header.hpp"

namespace fre2d {
namespace detail::camera {
// practically you don't use them.
inline constexpr GLfloat default_width{800.f};
inline constexpr GLfloat default_height{600.f};
inline constexpr glm::vec3 rotation_axis{0.f, 0.f, 1.f};
inline constexpr glm::vec3 empty_vec3{
  0.f, 0.f, 0.f}; // used for compare position vector
inline constexpr glm::vec3 default_position{0.f, 0.f, 1.f};
inline constexpr glm::vec3 front_vec{-rotation_axis};
inline constexpr glm::vec3 up_vec{0.f, 1.f, 0.f};
} // namespace detail::camera

class Camera {
 public:
  // always keep width and height same as your framebuffer.
  explicit Camera(
    GLfloat width = detail::camera::default_width,
    GLfloat height = detail::camera::default_height
  ) noexcept;
  ~Camera() = default;

  void resize(GLfloat width, GLfloat height) noexcept;
  void set_position(
    glm::vec3 const& position
  ) noexcept; // change camera position to given position.
  void move_camera(
    glm::vec3 const& position
  ) noexcept; // move camera with given position
  void set_zoom_factor(GLfloat zoom_factor) noexcept;
  void rotate_camera(GLfloat radians) noexcept;

  [[nodiscard]] glm::mat4 const& get_projection_matrix() const noexcept;
  [[nodiscard]] glm::mat4 get_view_matrix() const noexcept;
  [[nodiscard]] glm::mat4 get_view_matrix_no_zoom() const noexcept;
  [[nodiscard]] glm::vec3 const& get_camera_position() const noexcept;
  [[nodiscard]] GLfloat const& get_zoom_factor() const noexcept;

  // don't update yourself since it won't make any difference, fre2d will do
  // it when it needs to be.
  void update_projection_matrix() noexcept;

 private:
  glm::mat4 _projection;
  glm::mat4 _view, _view_nz;
  glm::vec3 _position;
  GLfloat _zoom_factor;
  GLfloat _width;
  GLfloat _height;
  GLfloat _rotation; // radians
};
} // namespace fre2d