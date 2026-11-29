// SPDX-License-Identifier: MIT
// Copyright (c) 2024-2026 Ferhat Geçdoğan.
// This file is part of fre2d.
//
#include <camera.hpp>
#include <error.hpp>
#include <rectangle.hpp>
#include <renderer.hpp>

namespace fre2d {
// TODO: check for double initialization
Rectangle::Rectangle() noexcept {}

Rectangle::Rectangle(
  GLsizei width,
  GLsizei height,
  glm::vec2 const& position,
  std::array<glm::vec4, 4> const& color,
  Texture const& texture,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->initialize_rectangle(
    width,
    height,
    position,
    color,
    texture,
    rotation_rads,
    flip_vertically,
    flip_horizontally
  );
}

Rectangle::Rectangle(
  GLsizei width,
  GLsizei height,
  glm::vec2 const& position,
  glm::vec4 const& color,
  Texture const& texture,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->initialize_rectangle(
    width,
    height,
    position,
    color,
    texture,
    rotation_rads,
    flip_vertically,
    flip_horizontally
  );
}

// TODO: check for double initialization; especially Mesh class since we
// generate new VAO instead of passing current one and set buffer attributes one
// more time.
void Rectangle::initialize_rectangle(
  GLsizei width,
  GLsizei height,
  glm::vec2 const& position,
  std::array<glm::vec4, 4> const& color,
  Texture const& texture,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->_vertices = {
    Vertex(glm::vec2(-0.5f, -0.5f), color[0], glm::vec2(0.0f, 0.0f)),
    Vertex(glm::vec2(0.5f, -0.5f), color[1], glm::vec2(1.0f, 0.0f)),
    Vertex(glm::vec2(0.5f, 0.5f), color[2], glm::vec2(1.0f, 1.0f)),
    Vertex(glm::vec2(-0.5f, 0.5f), color[3], glm::vec2(0.0f, 1.0f))};

  this->_mesh.initialize(this->_vertices, {0, 1, 2, 2, 3, 0}, texture);
  this->initialize_drawable(
    glm::vec3(width, height, 0.f),
    position,
    rotation_rads,
    flip_vertically,
    flip_horizontally
  );
}

// TODO: check for double initialization
void Rectangle::initialize_rectangle(
  GLsizei width,
  GLsizei height,
  glm::vec2 const& position,
  glm::vec4 const& color,
  Texture const& texture,
  GLfloat rotation_rads,
  bool flip_vertically,
  bool flip_horizontally
) noexcept {
  this->_vertices = {
    Vertex(glm::vec2(-0.5f, -0.5f), color, glm::vec2(0.0f, 0.0f)),
    Vertex(glm::vec2(0.5f, -0.5f), color, glm::vec2(1.0f, 0.0f)),
    Vertex(glm::vec2(0.5f, 0.5f), color, glm::vec2(1.0f, 1.0f)),
    Vertex(glm::vec2(-0.5f, 0.5f), color, glm::vec2(0.0f, 1.0f))};

  this->_mesh.initialize(this->_vertices, {0, 1, 2, 2, 3, 0}, texture);
  this->initialize_drawable(
    glm::vec3(width, height, 0.f),
    position,
    rotation_rads,
    flip_vertically,
    flip_horizontally
  );
}

void Rectangle::set_uv_rect(
  GLfloat u0, GLfloat v_bottom, GLfloat u1, GLfloat v_top
) noexcept {
  if(this->_vertices.size() < 4) {
    return;
  }
  this->_vertices[0].set_tex_coord(glm::vec2(u0, v_bottom));
  this->_vertices[1].set_tex_coord(glm::vec2(u1, v_bottom));
  this->_vertices[2].set_tex_coord(glm::vec2(u1, v_top));
  this->_vertices[3].set_tex_coord(glm::vec2(u0, v_top));
  this->_mesh.get_vbo().bind();
  glBufferSubData(
    GL_ARRAY_BUFFER,
    0,
    static_cast<GLsizeiptr>(this->_vertices.size() * sizeof(Vertex)),
    this->_vertices.data()
  );
}

void Rectangle::draw(
  Shader const& shader, std::unique_ptr<Renderer> const& rnd
) noexcept {
  this->draw(shader, rnd->get_camera(), rnd->get_light_manager());
}

void Rectangle::draw(
  Shader const& shader,
  std::unique_ptr<Camera> const& cam,
  std::unique_ptr<LightManager> const& lm
) noexcept {
  this->before_draw(shader, cam, lm);
  shader.use();
  this->_mesh.get_vao().bind();
  this->_mesh.get_ebo().bind();
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
} // namespace fre2d