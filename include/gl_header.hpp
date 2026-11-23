// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#pragma once

#if defined(__EMSCRIPTEN__) || defined(FRE2D_EMSCRIPTEN)
#  include <GLES3/gl3.h>
using GLdouble = double;
#else
#  include <glad/glad.h>
#endif
