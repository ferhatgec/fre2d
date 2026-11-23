// MIT License
//
// Copyright (c) 2024-2025 Ferhat Geçdoğan All Rights Reserved.
// Distributed under the terms of the MIT License.
//
#include <iostream>
#include <renderer.hpp>

namespace fre2d {
Renderer::Renderer() noexcept
    : _width{detail::renderer::default_width},
      _height{detail::renderer::default_height},
      _initialized{false} {}

Renderer::Renderer(GLsizei width, GLsizei height) noexcept
    : _width{width}, _height{height}, _initialized{false} {
  this->attach_framebuffer(std::make_unique<Framebuffer>(width, height));
  this->attach_camera(std::make_unique<Camera>(width, height));
  this->attach_light_manager(std::make_unique<LightManager>());
  this->_initialized = true;
}

void Renderer::attach_framebuffer(std::unique_ptr<Framebuffer> fb) noexcept {
  this->_framebuffer = std::move(fb);
  if(this->_lm && this->_camera && !this->_initialized) {
    this->_initialized = true;
  }
}

void Renderer::attach_camera(std::unique_ptr<Camera> cam) noexcept {
  this->_camera = std::move(cam);
  if(this->_lm && this->_framebuffer && !this->_initialized) {
    this->_initialized = true;
  }
}

void Renderer::attach_light_manager(std::unique_ptr<LightManager> lm) noexcept {
  this->_lm = std::move(lm);
  if(this->_camera && this->_framebuffer && !this->_initialized) {
    this->_initialized = true;
  }
}

void Renderer::resize(GLsizei width, GLsizei height) noexcept {
  if(this->is_initialized()) {
    this->_framebuffer->resize(width, height);
    this->_camera->resize(width, height);
  } else {
    std::cout << "fre2d error: cannot resize renderer since either framebuffer "
                 "or camera is not yet initialized.\n";
  }
}

[[nodiscard]] std::unique_ptr<Framebuffer> const&
Renderer::get_framebuffer() const noexcept {
  return this->_framebuffer;
}

[[nodiscard]] std::unique_ptr<Camera> const&
Renderer::get_camera() const noexcept {
  return this->_camera;
}

[[nodiscard]] GLsizei const& Renderer::get_width() const noexcept {
  return this->_width;
}

[[nodiscard]] GLsizei const& Renderer::get_height() const noexcept {
  return this->_height;
}

[[nodiscard]] bool const& Renderer::is_initialized() const noexcept {
  return this->_initialized;
}

[[nodiscard]] std::unique_ptr<LightManager> const&
Renderer::get_light_manager() const noexcept {
  return this->_lm;
}
} // namespace fre2d