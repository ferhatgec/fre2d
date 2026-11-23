// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <camera.hpp>
#include <drawable.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <helper_funcs.hpp>
#include <renderbuffer.hpp>
#include <renderer.hpp>

namespace fre2d {
Drawable::Drawable() noexcept
    : _position{detail::drawable::default_position},
      _scale{detail::drawable::default_scale},
      _rotation_rads{detail::drawable::default_rotation_radians},
      _model_matrix_update_required{true},
      _ignore_zoom{detail::drawable::default_ignore_zoom},
      _flip_vertically{detail::drawable::default_flip_vertically},
      _flip_horizontally{detail::drawable::default_flip_horizontally},
      _relative_pos{0.f, 0.f} {}

Drawable::Drawable(
  glm::vec3 const& scale,
  glm::vec2 const& position,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept
    : _relative_pos{0.f, 0.f} {
  this->initialize_drawable(
    scale, position, rotation_rads, flip_vertically, flip_horizontally
  );
}

void Drawable::set_position(glm::vec2 const& position) noexcept {
  if(detail::nearly_equals(this->_position, position)) {
    return;
  }
  this->_position = position;
  this->_model_matrix_update_required = true;
}

void Drawable::set_rotation(GLfloat rotation_rads) noexcept {
  if(detail::nearly_equals(this->_rotation_rads, rotation_rads)) {
    return;
  }
  this->_rotation_rads = rotation_rads;
  this->_model_matrix_update_required = true;
}

void Drawable::set_scale(glm::vec3 const& scale) noexcept {
  if(detail::nearly_equals(this->_scale, scale)) {
    return;
  }
  this->_scale = scale;
  this->_model_matrix_update_required = true;
}

void Drawable::set_flip_vertically(bool flip_vertically) noexcept {
  this->_flip_vertically = flip_vertically;
}

void Drawable::set_flip_horizontally(bool flip_horizontally) noexcept {
  this->_flip_horizontally = flip_horizontally;
}

void Drawable::set_affected_by_light(bool affected_by_light) noexcept {
  this->_affected_by_light = affected_by_light;
}

[[nodiscard]] glm::vec2 const& Drawable::get_position() const noexcept {
  return this->_position;
}

[[nodiscard]] glm::vec3 const& Drawable::get_scale() const noexcept {
  return this->_scale;
}

[[nodiscard]] GLfloat const& Drawable::get_rotation() const noexcept {
  return this->_rotation_rads;
}

// TODO: mesh might be uninitialized. so we need to check.
[[nodiscard]] Mesh const& Drawable::get_mesh() const noexcept {
  return this->_mesh;
}

[[nodiscard]] glm::vec2& Drawable::get_position_mutable() noexcept {
  return this->_position;
}

[[nodiscard]] glm::vec3& Drawable::get_scale_mutable() noexcept {
  return this->_scale;
}

[[nodiscard]] GLfloat& Drawable::get_rotation_mutable() noexcept {
  return this->_rotation_rads;
}

[[nodiscard]] Mesh& Drawable::get_mesh_mutable() noexcept {
  return this->_mesh;
}

[[nodiscard]] bool const& Drawable::get_flip_vertically() const noexcept {
  return this->_flip_vertically;
}

[[nodiscard]] bool const& Drawable::get_flip_horizontally() const noexcept {
  return this->_flip_horizontally;
}

[[nodiscard]] glm::mat4 const& Drawable::get_model_matrix() noexcept {
  if(this->is_matrix_update_required()) {
    // actually it's for Label so we may separate it later.
    glm::vec2 const real_pos = this->_position + this->_relative_pos;
    this->_model = glm::translate(
      glm::mat4(1.f),
      glm::vec3(real_pos - glm::vec2{this->_relative_pos.x, 0.f}, 0.f)
    );
    this->_model = glm::rotate(
      this->_model, this->_rotation_rads, detail::camera::rotation_axis
    );
    if(!detail::nearly_equals(this->_relative_pos, {0.f, 0.f})) {
      this->_model = glm::translate(this->_model, glm::vec3(-real_pos, 0.f));
    }
    this->_model = glm::scale(this->_model, this->_scale);
    this->_model_matrix_update_required = false;
  }
  return this->_model;
}

[[nodiscard]] bool const& Drawable::get_affected_by_light() const noexcept {
  return this->_affected_by_light;
}

[[nodiscard]] glm::mat4 Drawable::get_model_matrix_custom(
  glm::vec3 const& scale, glm::vec2 const& position, GLfloat rotation_rads
) noexcept {
  glm::mat4 model = glm::translate(glm::mat4(1.f), glm::vec3(position, 0.f));
  model = glm::rotate(model, rotation_rads, detail::camera::rotation_axis);
  model = glm::scale(model, scale);
  return model;
}

[[nodiscard]] bool const& Drawable::is_matrix_update_required() const noexcept {
  return this->_model_matrix_update_required;
}

void Drawable::initialize_drawable(
  glm::vec3 const& scale,
  glm::vec2 const& position,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->_position = position;
  this->_rotation_rads = rotation_rads;
  this->_scale = scale;
  this->_model_matrix_update_required = true;
  this->_flip_vertically = flip_vertically;
  this->_flip_horizontally = flip_horizontally;
}

void Drawable::set_ignore_zoom(bool ignore_zoom) noexcept {
  this->_ignore_zoom = ignore_zoom;
}

[[nodiscard]] bool Drawable::get_ignore_zoom() const noexcept {
  return this->_ignore_zoom;
}

// sets shader uniforms
void Drawable::before_draw(
  Shader const& shader, std::unique_ptr<Renderer> const& rnd
) noexcept {
  this->before_draw(shader, rnd->get_camera(), rnd->get_light_manager());
}

void Drawable::before_draw_custom(
  Shader const& shader, std::unique_ptr<Renderer> const& rnd
) noexcept {}

void Drawable::before_draw(
  Shader const& shader,
  std::unique_ptr<Camera> const& cam,
  std::unique_ptr<LightManager> const& lm
) noexcept {
  this->get_mesh().get_vao().bind();
  shader.use();
  glm::mat4 model = this->get_model_matrix();
  if(this->get_ignore_zoom()) {
    GLfloat const z = cam->get_zoom_factor();
    if(z > std::numeric_limits<GLfloat>::epsilon()) {
      glm::vec3 const anchor{
        this->_position.x, this->_position.y + this->_relative_pos.y, 0.f};
      GLfloat const inv_z = 1.f / z;
      model = glm::translate(glm::mat4(1.f), anchor) *
              glm::scale(glm::mat4(1.f), glm::vec3(inv_z, inv_z, 1.f)) *
              glm::translate(glm::mat4(1.f), -anchor) * model;
    }
  }
  shader.set_float_mat4x4("Model", model);
  shader.set_float_mat4x4("View", cam->get_view_matrix());
  shader.set_float_mat4x4("Projection", cam->get_projection_matrix());
  shader.set_bool("UseTexture", this->get_mesh().get_texture().has_value());
  shader.set_bool("FlipVertically", this->_flip_vertically);
  shader.set_bool("FlipHorizontally", this->_flip_horizontally);
  shader.set_bool("AffectedByLight", this->_affected_by_light);
  shader.set_float_vec4("TintColor", this->_tint_color);
  this->before_draw_custom(shader, cam, lm);
  lm->bind();
  lm->update_buffers();
  shader.set_float_vec4(
    "global_ambient_light.color", lm->get_ambient_light().get_color()
  );
  shader.set_int("TextureSampler", 0);
  // no texture given
  if(!this->get_mesh().get_texture().has_value()) {
    Texture::get_default_texture().bind(0);
  } else {
    this->get_mesh().get_texture()->bind(0);
  }
  this->get_mesh().get_vao().unbind();
}

void Drawable::before_draw_custom(
  Shader const& shader,
  std::unique_ptr<Camera> const& cam,
  std::unique_ptr<LightManager> const& lm
) noexcept {}
} // namespace fre2d