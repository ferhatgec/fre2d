// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#include <memory>
#include <unordered_map>
#include <unordered_set>
#include "font_manager.hpp"
#include "shader.hpp"
#include "texture.hpp"
#include "vertex_array.hpp"
#include "vertex_buffer.hpp"

namespace fre2d {
namespace detail::font {
inline constexpr FT_UInt default_font_height{36};
} // namespace detail::font

using FreeType_Face = std::remove_pointer_t<FT_Face>;

class Font {
 public:
  friend class Label;
  struct Character {
    Texture texture;
    glm::ivec2 size;
    glm::ivec2 bearing;
    GLuint advance;
  };

  Font() noexcept = default;
  Font(
    FontManager const& font_manager,
    char const* font_path,
    FT_UInt font_size = detail::font::default_font_height,
    bool create_space_if_missing = false,
    FT_UInt space_width_px = 0
  ) noexcept;
  ~Font() noexcept = default;

  void initialize_font(
    FontManager const& font_manager,
    char const* font_path,
    FT_UInt font_size = detail::font::default_font_height,
    bool create_space_if_missing = false,
    FT_UInt space_width_px = 0
  );

  [[nodiscard]] FT_UInt get_font_size() const noexcept {
    return this->_font_size;
  }

  [[nodiscard]] bool has_glyph(char32_t codepoint) const noexcept;
  [[nodiscard]] Character const* get_glyph(char32_t codepoint) const noexcept;

 private:
  [[nodiscard]] Character const* load_unicode_glyph(
    char32_t codepoint
  ) const noexcept;

  std::shared_ptr<FreeType_Face> _face{nullptr};
  FT_UInt _font_size{0};
  std::unordered_map<char, Character> _char_map;
  mutable std::unordered_map<char32_t, Character> _unicode_map;
  mutable std::unordered_set<char32_t> _missing_unicode;
};
} // namespace fre2d