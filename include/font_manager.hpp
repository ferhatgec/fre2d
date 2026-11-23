// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <ft2build.h>
#include <cstddef>
#include <type_traits>
#include FT_FREETYPE_H

namespace fre2d {
namespace detail::font_manager {
static constexpr bool initialize_now{true};
} // namespace detail::font_manager

// FT_Library is opaque pointer; but I kinda like hinting such that it's a
// pointer.
using FreeType_Library = std::remove_pointer_t<FT_Library>;
class FontManager {
 public:
  static FreeType_Library* ft;

  explicit FontManager(
    bool initialize_now = detail::font_manager::initialize_now
  ) noexcept;
  FontManager(FontManager const& other) noexcept;
  FontManager& operator=(FontManager const& other) noexcept;
  ~FontManager() noexcept;
  void initialize() const noexcept;

  [[nodiscard]] static bool is_initialized() noexcept;

 private:
  static std::size_t _ref_count;
  mutable bool _owns_ref{false};
};
} // namespace fre2d