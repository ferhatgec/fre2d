// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <source_location>
#include <vector>
#include "light.hpp"
#include "ssbo.hpp"

namespace fre2d {
class LightManager {
 public:
  LightManager() noexcept;

  void initialize() noexcept;
  void bind() const noexcept;
  void update_buffers() noexcept;

  [[nodiscard]] std::vector<PointLight> const&
  get_point_lights() const noexcept;
  [[nodiscard]] const SSBO& get_point_lights_ssbo() const noexcept;
  [[nodiscard]] PointLight const& get_point_light(
    std::size_t index
  ) const noexcept;
  [[nodiscard]] PointLight& get_point_light_mutable(std::size_t index) noexcept;

  void push_point_light(PointLight const& pl) noexcept;
  void remove_point_light(std::size_t index) noexcept;
  void modify_point_light(std::size_t index, PointLight const& pl) noexcept;
  void clear_point_lights() noexcept;

  [[nodiscard]] AmbientLight const& get_ambient_light() const noexcept;

  [[nodiscard]] AmbientLight& get_ambient_light_mutable() noexcept;

 protected:
  std::vector<PointLight> _point_lights;
  SSBO _point_light_ssbo;
  GLuint _point_light_ubo{0};
  std::size_t _point_lights_diff;
  bool _point_lights_modified;

  AmbientLight _ambient_light;

 private:
  void check_size_and_index(
    std::size_t index,
    std::source_location const& src = std::source_location::current()
  ) const;
};
} // namespace fre2d