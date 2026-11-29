// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <iostream>
#include <light_manager.hpp>

namespace fre2d {
LightManager::LightManager() noexcept
    : _point_lights_diff{0}, _point_lights_modified{false} {}

void LightManager::initialize() noexcept {
#if defined(__EMSCRIPTEN__) || defined(FRE2D_EMSCRIPTEN)
  if(this->_point_light_ubo == 0) {
    glGenBuffers(1, &this->_point_light_ubo);
  }
  glBindBuffer(GL_UNIFORM_BUFFER, this->_point_light_ubo);
  glBufferData(
    GL_UNIFORM_BUFFER,
    64 * sizeof(PointLight) + sizeof(glm::ivec4),
    nullptr,
    GL_DYNAMIC_DRAW
  );
  glBindBufferBase(GL_UNIFORM_BUFFER, 0, this->_point_light_ubo);
  glBindBuffer(GL_UNIFORM_BUFFER, 0);
#else
  // OpenGL 4.5 SSBO on binding 0
  this->_point_light_ssbo.empty_initialize(0);
#endif
}

void LightManager::bind() const noexcept {
#if defined(__EMSCRIPTEN__) || defined(FRE2D_EMSCRIPTEN)
  if(this->_point_light_ubo != 0) {
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, this->_point_light_ubo);
  }
#else
  this->_point_light_ssbo.bind();
#endif
}

void LightManager::update_buffers() noexcept {
  if(!this->_point_lights_modified)
    return;

  this->_point_lights_modified = false;

#if defined(__EMSCRIPTEN__) || defined(FRE2D_EMSCRIPTEN)
  if(this->_point_light_ubo == 0)
    return;
  struct LightUboBlock {
    PointLight lights[64];
    glm::ivec4 meta;
  };
  static_assert(sizeof(PointLight) == 64);
  std::size_t const count =
    std::min<std::size_t>(this->_point_lights.size(), 64);
  glBindBuffer(GL_UNIFORM_BUFFER, this->_point_light_ubo);
  if(count > 0) {
    glBufferSubData(
      GL_UNIFORM_BUFFER,
      0,
      count * sizeof(PointLight),
      this->_point_lights.data()
    );
  }
  glm::ivec4 const meta{static_cast<int>(count), 0, 0, 0};
  glBufferSubData(
    GL_UNIFORM_BUFFER, 64 * sizeof(PointLight), sizeof(glm::ivec4), &meta
  );
  glBindBuffer(GL_UNIFORM_BUFFER, 0);
  this->_point_lights_diff = 0;
#else
  if(this->_point_lights_diff != 0) {
    this->_point_light_ssbo.bind();
    glBufferData(
      GL_SHADER_STORAGE_BUFFER,
      sizeof(PointLight) * this->_point_lights.size(),
      this->_point_lights.data(),
      GL_DYNAMIC_DRAW
    );
    this->_point_lights_diff = 0;
    return;
  }
  this->_point_light_ssbo.bind();
  if(!this->_point_lights.empty()) {
    glBufferSubData(
      GL_SHADER_STORAGE_BUFFER,
      0,
      sizeof(PointLight) * this->_point_lights.size(),
      this->_point_lights.data()
    );
  }
#endif
}

[[nodiscard]] std::vector<PointLight> const&
LightManager::get_point_lights() const noexcept {
  return this->_point_lights;
}

[[nodiscard]] SSBO const& LightManager::get_point_lights_ssbo() const noexcept {
  return this->_point_light_ssbo;
}

void LightManager::push_point_light(PointLight const& pl) noexcept {
  this->_point_lights.push_back(pl);
  this->_point_lights_modified = true;
  ++this->_point_lights_diff;
  this->update_buffers();
}

// index 1
// size 2
void LightManager::remove_point_light(std::size_t index) noexcept {
  this->check_size_and_index(index);
  this->_point_lights.erase(this->_point_lights.begin() + index);
  this->_point_lights_modified = true;
  --this->_point_lights_diff;
  this->update_buffers();
}

void LightManager::modify_point_light(
  std::size_t index, PointLight const& pl
) noexcept {
  this->check_size_and_index(index);
  this->_point_lights[index] = pl;
  this->_point_lights_modified = true;
}

void LightManager::clear_point_lights() noexcept {
  if(this->_point_lights.empty())
    return;
  this->_point_lights.clear();
  this->_point_lights_diff = 1;
  this->_point_lights_modified = true;
  this->update_buffers();
}

void LightManager::check_size_and_index(
  std::size_t index, std::source_location const& src
) const {
  if(this->_point_lights.size() <= index) {
    std::cerr << "fre2d warning: LightManager::" << src.function_name() << "("
              << index << ") operation cannot be applied to buffer ID of "
              << this->_point_light_ssbo.get_ssbo_id()
              << ", current size of vector is " << this->_point_lights.size()
              << ".\n";
    std::abort();
  }
}

[[nodiscard]] PointLight const& LightManager::get_point_light(
  std::size_t index
) const noexcept {
  this->check_size_and_index(index);
  return this->_point_lights[index];
}

[[nodiscard]] PointLight& LightManager::get_point_light_mutable(
  std::size_t index
) noexcept {
  this->check_size_and_index(index);
  this->_point_lights_modified = true;
  return this->_point_lights[index];
}

[[nodiscard]] AmbientLight const&
LightManager::get_ambient_light() const noexcept {
  return this->_ambient_light;
}

[[nodiscard]] AmbientLight& LightManager::get_ambient_light_mutable() noexcept {
  return this->_ambient_light;
}
} // namespace fre2d