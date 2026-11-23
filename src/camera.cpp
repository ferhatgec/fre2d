// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <camera.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <helper_funcs.hpp>

namespace fre2d {
Camera::Camera(GLfloat width, GLfloat height) noexcept
    : _position{0.f, 0.f, 1.f},
      _zoom_factor{1.f},
      _width{width},
      _height{height},
      _rotation{0.f} {
  this->update_projection_matrix();
}

void Camera::resize(GLfloat width, GLfloat height) noexcept {
  // check if size is same. so we don't need to update projection matrix.
  if(
    detail::nearly_equals(this->_width, width) &&
    detail::nearly_equals(this->_height, height)
  ) {
    return;
  }
  this->_width = width;
  this->_height = height;
  this->update_projection_matrix();
}

void Camera::set_position(glm::vec3 const& position) noexcept {
  // check if position is same so we don't need to update view matrix.
  if(detail::nearly_equals(this->_position, position)) {
    return;
  }
  this->_position = position;
}

void Camera::move_camera(glm::vec3 const& position) noexcept {
  // check if position nearly equal to (0, 0, 0) so we don't need to update view
  // matrix.
  if(detail::nearly_equals(position, detail::camera::empty_vec3)) {
    return;
  }
  this->_position += position;
}

void Camera::set_zoom_factor(GLfloat zoom_factor) noexcept {
  if(detail::nearly_equals(this->_zoom_factor, zoom_factor)) {
    return;
  }
  this->_zoom_factor = std::fmaxf(0.f, zoom_factor);
}

void Camera::rotate_camera(GLfloat radians) noexcept {
  if(detail::nearly_equals(this->_rotation, radians)) {
    return;
  }
  this->_rotation = radians;
}

[[nodiscard]] glm::mat4 const& Camera::get_projection_matrix() const noexcept {
  return this->_projection;
}

// TODO: why not trigger it to update view matrix only when some parts of it
// changed?
[[nodiscard]] glm::mat4 Camera::get_view_matrix() const noexcept {
  glm::mat4 const view = glm::lookAt(
    this->_position,
    this->_position + detail::camera::front_vec,
    detail::camera::up_vec
  );
  return glm::scale(
           glm::mat4(1.f),
           glm::vec3(this->_zoom_factor, this->_zoom_factor, 1.f)
         ) *
         glm::rotate(
           glm::mat4(1.f), this->_rotation, detail::camera::rotation_axis
         ) *
         view;
}

[[nodiscard]] glm::mat4 Camera::get_view_matrix_no_zoom() const noexcept {
  return glm::lookAt(
    this->_position,
    this->_position + detail::camera::front_vec,
    detail::camera::up_vec
  );
}

[[nodiscard]] glm::vec3 const& Camera::get_camera_position() const noexcept {
  return this->_position;
}

[[nodiscard]] GLfloat const& Camera::get_zoom_factor() const noexcept {
  return this->_zoom_factor;
}

// set (0, 0) as its center.
void Camera::update_projection_matrix() noexcept {
  this->_projection = glm::ortho(
    -this->_width / 2.f,
    this->_width / 2.f,
    -this->_height / 2.f,
    this->_height / 2.f,
    -10.f,
    10.f
  );
}
} // namespace fre2d