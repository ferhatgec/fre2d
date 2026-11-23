// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <font_manager.hpp>
#include <iostream>

namespace fre2d {
FreeType_Library* FontManager::ft = nullptr;
std::size_t FontManager::_ref_count = 0;

FontManager::FontManager(bool initialize_now) noexcept {
  if(initialize_now) {
    this->initialize();
  }
}

FontManager::FontManager(FontManager const& other) noexcept {
  if(other._owns_ref) {
    ++FontManager::_ref_count;
    this->_owns_ref = true;
  }
}

FontManager& FontManager::operator=(FontManager const& other) noexcept {
  if(this == &other) {
    return *this;
  }
  if(other._owns_ref && !this->_owns_ref) {
    ++FontManager::_ref_count;
    this->_owns_ref = true;
  } else if(!other._owns_ref && this->_owns_ref) {
    if(FontManager::_ref_count > 0) {
      --FontManager::_ref_count;
    }
    this->_owns_ref = false;
    if(FontManager::_ref_count == 0 && FontManager::ft) {
      FT_Done_FreeType(FontManager::ft);
      FontManager::ft = nullptr;
    }
  }
  return *this;
}

FontManager::~FontManager() noexcept {
  if(this->_owns_ref) {
    this->_owns_ref = false;
    if(FontManager::_ref_count > 0) {
      --FontManager::_ref_count;
    }
    if(FontManager::_ref_count == 0 && FontManager::ft) {
      FT_Done_FreeType(FontManager::ft);
      FontManager::ft = nullptr;
    }
  }
}

void FontManager::initialize() const noexcept {
  if(this->_owns_ref && FontManager::ft) {
    return;
  }
  if(!FontManager::ft) {
    if(FT_Init_FreeType(&FontManager::ft) != 0) {
      std::cout
        << "error: FontManager::initialize(): cannot initialize FreeType!\n";
      FontManager::ft = nullptr;
      return;
    }
  }
  ++FontManager::_ref_count;
  this->_owns_ref = true;
}

[[nodiscard]] bool FontManager::is_initialized() noexcept {
  return FontManager::ft != nullptr;
}
} // namespace fre2d