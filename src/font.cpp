// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <font.hpp>
#include <iostream>

namespace fre2d {
Font::Font(
  FontManager const& font_manager,
  char const* font_path,
  FT_UInt font_size,
  bool create_space_if_missing,
  FT_UInt space_width_px
) noexcept {
  this->initialize_font(
    font_manager, font_path, font_size, create_space_if_missing, space_width_px
  );
}

void Font::initialize_font(
  FontManager const& font_manager,
  char const* font_path,
  FT_UInt font_size,
  bool create_space_if_missing,
  FT_UInt space_width_px
) {
  if(!fre2d::FontManager::is_initialized()) {
    font_manager.initialize();
  }
  this->_char_map.clear();
  this->_unicode_map.clear();
  this->_missing_unicode.clear();
  this->_font_size = font_size;
  FreeType_Face* raw_face = nullptr;
  if(
    FT_New_Face(fre2d::FontManager::ft, font_path, 0, &raw_face) != 0 ||
    !raw_face
  ) {
    std::cout << "error: Font::initialize(): failed to load font " << font_path
              << '\n';
    return;
  }
  this->_face.reset(raw_face, [](FreeType_Face* f) {
    if(f && fre2d::FontManager::is_initialized()) {
      FT_Done_Face(f);
    }
  });
  FT_Set_Pixel_Sizes(this->_face.get(), 0, this->_font_size);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

  auto const make_synthetic_space = [&]() -> Character {
    FT_UInt const px =
      space_width_px > 0
        ? space_width_px
        : (this->_font_size >= 4 ? (this->_font_size * 42u) / 100u : 1u);
    Character ch;
    ch.size = glm::ivec2{0, 0};
    ch.bearing = glm::ivec2{0, 0};
    ch.advance = static_cast<GLuint>(px << 6);
    return ch;
  };

  // preload ASCII/extended ASCII for existing Label lookups;
  // additional Unicode codepoints are loaded on demand via get_glyph().
  for(unsigned char c = 0; c < 255; c++) {
    if(c == ' ') {
      if(
        FT_UInt const idx = FT_Get_Char_Index(this->_face.get(), ' ');
        idx == 0 && create_space_if_missing
      ) {
        this->_char_map.insert({' ', make_synthetic_space()});
        continue;
      }
    } else if(FT_Get_Char_Index(this->_face.get(), c) == 0) {
      continue;
    }
    if(FT_Load_Char(this->_face.get(), c, FT_LOAD_RENDER) != 0) {
      if(c == ' ' && create_space_if_missing) {
        this->_char_map.insert({' ', make_synthetic_space()});
        continue;
      }
      std::cout << "error: Font::initialize(): failed to load char '" << c
                << "'\n";
      continue;
    }
    if(
      c == ' ' && create_space_if_missing && this->_face->glyph->advance.x == 0
    ) {
      this->_char_map.insert({' ', make_synthetic_space()});
      continue;
    }
    Character ch;
    ch.texture.load_from_data(
      this->_face->glyph->bitmap.buffer,
      this->_face->glyph->bitmap.width,
      this->_face->glyph->bitmap.rows,
      false,
      false,
      Texture::WrapOptions{GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE},
      FormatRed
    );
    ch.size = glm::ivec2(
      this->_face->glyph->bitmap.width, this->_face->glyph->bitmap.rows
    );
    ch.bearing = glm::ivec2(
      this->_face->glyph->bitmap_left, this->_face->glyph->bitmap_top
    );
    ch.advance = this->_face->glyph->advance.x;
    this->_char_map.insert({static_cast<char>(c), ch});
  }
}

bool Font::has_glyph(char32_t codepoint) const noexcept {
  if(
    codepoint < 255 && this->_char_map.contains(static_cast<char>(codepoint))
  ) {
    return true;
  }
  if(this->_unicode_map.contains(codepoint)) {
    return true;
  }
  if(this->_missing_unicode.contains(codepoint)) {
    return false;
  }
  if(!this->_face) {
    return false;
  }
  return FT_Get_Char_Index(
           this->_face.get(), static_cast<FT_ULong>(codepoint)
         ) != 0;
}

Font::Character const* Font::load_unicode_glyph(
  char32_t codepoint
) const noexcept {
  if(!this->_face || this->_font_size == 0) {
    return nullptr;
  }
  if(this->_missing_unicode.contains(codepoint)) {
    return nullptr;
  }
  if(FT_Get_Char_Index(this->_face.get(), static_cast<FT_ULong>(codepoint)) == 0) {
    this->_missing_unicode.insert(codepoint);
    return nullptr;
  }
  FT_Set_Pixel_Sizes(this->_face.get(), 0, this->_font_size);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  if(
    FT_Load_Char(
      this->_face.get(), static_cast<FT_ULong>(codepoint), FT_LOAD_RENDER
    ) != 0
  ) {
    return nullptr;
  }
  Character ch;
  ch.texture.load_from_data(
    this->_face->glyph->bitmap.buffer,
    this->_face->glyph->bitmap.width,
    this->_face->glyph->bitmap.rows,
    false,
    false,
    Texture::WrapOptions{GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE},
    FormatRed
  );
  ch.size = glm::ivec2(
    this->_face->glyph->bitmap.width, this->_face->glyph->bitmap.rows
  );
  ch.bearing =
    glm::ivec2(this->_face->glyph->bitmap_left, this->_face->glyph->bitmap_top);
  ch.advance = this->_face->glyph->advance.x;
  auto [it, _] = this->_unicode_map.emplace(codepoint, std::move(ch));
  return &it->second;
}

Font::Character const* Font::get_glyph(char32_t codepoint) const noexcept {
  if(codepoint < 255) {
    if(
      auto const it = this->_char_map.find(static_cast<char>(codepoint));
      it != this->_char_map.end()
    ) {
      return &it->second;
    }
  }
  if(
    auto const it = this->_unicode_map.find(codepoint);
    it != this->_unicode_map.end()
  ) {
    return &it->second;
  }
  return this->load_unicode_glyph(codepoint);
}
} // namespace fre2d