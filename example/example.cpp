#include <error.hpp>
#include <framebuffer.hpp>
#include <polygon.hpp>
#include <rectangle.hpp>
#include <circle.hpp>
#include <renderer.hpp>
#include <label.hpp>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <gl_header.hpp> // load after GLFW
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
#endif
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <functional>
#include <numbers>
#include <iostream>
#include <string>

namespace {
std::string resolve_example_asset(const char* filename) {
  const std::string candidates[] = {
    std::string("/example/") + filename,
    std::string("example/") + filename,
    std::string("../example/") + filename,
    std::string("../../example/") + filename,
    std::string(filename)
  };
  std::error_code ec;
  for (const auto& c : candidates) {
    if (std::filesystem::exists(c, ec)) {
      return c;
    }
  }
  return std::string("../../example/") + filename;
}
#ifdef __EMSCRIPTEN__
void emscripten_loop_thunk(void* arg) {
  auto* fn = static_cast<std::function<void()>*>(arg);
  (*fn)();
}
#endif
} // namespace

// it's only single file that shows fre2d example window; so it's okay to keep
// it in global scope.
using namespace fre2d;

std::unique_ptr<Renderer> renderer;
Framebuffer* g_custom_fb { nullptr };
GLFWwindow* g_window { nullptr };

void framebuffer_size_callback(GLFWwindow*, int, int);
void window_key_process(GLFWwindow*);
void window_scroll_callback(GLFWwindow*, double, double);

constexpr unsigned Width { 800 };
constexpr unsigned Height { 600 };

float delta_time { 0.f };

int main() {
  glfwInit();
#if defined(__EMSCRIPTEN__) || defined(FRE2D_EMSCRIPTEN)
  glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#else
  // use OpenGL 4.5
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
  // we use core profile; so for glad generator;
  // don't forget to select core profile.
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif

  GLFWwindow* window = glfwCreateWindow(Width, Height, "fre2d example", NULL, NULL);
  g_window = window;

  if (window == NULL) {
    std::cout << "error: failed to create window\n";
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  glfwSetScrollCallback(window, window_scroll_callback);

#if !defined(__EMSCRIPTEN__) && !defined(FRE2D_EMSCRIPTEN)
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "error: failed to initialize GLAD\n";
    glfwTerminate();
    return -1;
  }
#endif

  // we need to enable blending for text rendering.
  // TODO: this might be moved into Renderer initialize() function
  glEnable(GL_BLEND);
#if !defined(__EMSCRIPTEN__) && !defined(FRE2D_EMSCRIPTEN)
  glEnable(GL_DEBUG_OUTPUT);
  glDebugMessageCallback(error_callback, 0);
#endif
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // we will draw everything on to this framebuffer.
  Framebuffer custom_framebuffer(Width, Height, false);
  g_custom_fb = &custom_framebuffer;
  Rectangle custom_framebuffer_quad(Width, Height, detail::drawable::default_position, detail::drawable::default_color);


  constexpr auto main_framebuffer_vertex_shader = detail::framebuffer::default_vertex;
  constexpr auto main_framebuffer_fragment_shader =
  fre2d_default_glsl_version
  R"(
in vec2 TexCoords;
in vec4 Color;
out vec4 FragColor;
uniform sampler2D ScreenTexture; // main framebuffer
uniform sampler2D SecondaryTexture; // secondary framebuffer (custom) pass
void main() {
FragColor = texture(SecondaryTexture, TexCoords) * texture(ScreenTexture, TexCoords) * Color;
}
  )";

  renderer = std::make_unique<Renderer>();
  
  // create custom framebuffer with depth and stencil buffers attached to it.
  // TODO: do it optional since in 2D depth and stencil buffers are not used
  // frequently. also, do not use Framebuffer and Camera separately;
  // otherwise you have to sync window size changes yourself.
  renderer->attach_framebuffer(std::make_unique<Framebuffer>(Width, Height, false, main_framebuffer_vertex_shader, main_framebuffer_fragment_shader));
  renderer->attach_camera(std::make_unique<Camera>(Width, Height));
  renderer->attach_light_manager(std::make_unique<LightManager>());

  renderer->get_light_manager()->initialize();

  renderer->get_light_manager()->push_point_light(
      fre2d::PointLight(
          glm::vec2(-200.f, 200.f),
          glm::vec3 { 1.f, 1.0f, 1.0f },
          glm::vec3 { 0.f, 0.f, 0.9f},
          0.3f,
          0.09f,
          0.0f
      )
  );

  renderer->get_light_manager()->push_point_light(
    fre2d::PointLight(
      glm::vec2(0.f, 200.f),
      glm::vec3 { 1.0f, 1.0f, 1.0f },
      glm::vec3 { 0.f, 0.f, 0.f},
      0.0f,
      0.009f,
      0.00032f
    )
  );

  renderer->get_light_manager()->get_ambient_light_mutable().set_color(
      glm::vec4(0.f, 0.f, 0.f, 0.f)
  );


  renderer->get_light_manager()->update_buffers();

  // we attach SecondaryTexture uniform texture into main framebuffer.
  renderer->get_framebuffer()->set_additional_textures(std::vector {
      AdditionalTexturesInfo{1, "SecondaryTexture", custom_framebuffer.get_color_buffer()}
  });

  // create shader program using default shaders
  Shader default_shader(detail::shader::default_vertex, detail::shader::default_fragment);

  // framebuffer and camera stored as unique_ptr within Renderer class.
  const auto& fb = renderer->get_framebuffer();

  // load texture
  const std::string apt_path = resolve_example_asset("gechland.apartment.png");
  const std::string icon_path = resolve_example_asset("gechland.icon.png");
  const std::string font_path = resolve_example_asset("JetBrainsMono-Regular.ttf");
  Texture tex(apt_path.c_str());
  Texture tex1(icon_path.c_str());

  Rectangle rect(
    500,
    500,
    glm::vec2(-200.f, 200.f),
    detail::drawable::default_color,
    tex
  );

  // create polygon with given vertices.
  Polygon pol(
      20.f,
      20.f,
      std::vector {
          Vertex2{{-1.5f, -1.5f}, {1.f, 1.f, 1.f, 1.f}}, // left bottom
          Vertex2{{1.5f, -1.5f}, {1.f, 1.f, 1.f, 1.f}}, // right bottom
          Vertex2{{2.f, 1.5f}, {1.f, 0.f, 0.f, 1.f}}, // right top
          Vertex2{{-2.f, 1.5f}, {1.f, 0.f, 0.f, 1.f}} // left top
      },
      {200.f, 100.f},
      tex
  );

  // create already rotated rectangle
  Circle x(
      300,
      300,
      glm::vec2(0.f, 0.f),
      {1.f, 1.f, 1.f, 1.f},
      detail::circle::default_thickness,
      tex,
      std::numbers::pi_v<float> / 3.f
  );

  Circle ring(
      300,
      250,
      glm::vec2{-150.f, -150.f},
      {1.f, 0.f, 1.f, 0.5f},
      0.3f
  );

  // initialize font backend
  FontManager font_manager(true);

  // load font
  Font font(font_manager, font_path.c_str(), 96);

  // load default text shaders
  Shader text_shader(detail::label::default_vertex, detail::label::default_fragment);
  Shader circle_shader(detail::circle::default_vertex, detail::circle::default_fragment);

  // create label; you can change colors of each vertex.
  // or just set one vec4. for more advanced things; you can use custom shaders.
  // but remember that: fields should stay (i mean uniform variables).
  // we might do custom shading language that compiles to SPIR-V, GLSL and maybe
  // HLSL. but for now since we only support OpenGL it's okay to keep it raw GLSL.
  Label label(
      font,
      "Hello world",
      {250.f, 0.f},
      std::array<glm::vec4, 6> {
          glm::vec4{ 1.f, 0.f, 0.f, 0.5f},
          glm::vec4{1.f, 0.f, 0.f, 1.f},
          glm::vec4{1.f, 1.f, 1.f, 1.f},
          glm::vec4{1.f, 1.f, 1.f, 1.f},
          glm::vec4{1.f, 1.f, 1.f, 1.f},
          glm::vec4{1.f, 1.f, 1.f, 1.f},
      }
  );

  label.set_ignore_zoom(true);
  label.set_affected_by_light(false);

  // used for delta time calculation
  float last_frame { 0.0f };

  std::function<void()> tick_frame = [&]() {
    // delta time calculation
    auto current_frame { static_cast<float>(glfwGetTime()) };
    delta_time = current_frame - last_frame;
    last_frame = current_frame;

    float velocity { 2000.f * delta_time };

    // move label with I    keys
    //                J K L
    if(glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
      x.set_position(x.get_position() + glm::vec2{0.f, velocity});

    if(glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
      x.set_position(x.get_position() - glm::vec2{0.f, velocity});

    if(glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
      x.set_position(x.get_position() - glm::vec2{velocity, 0.f});

    if(glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)
      x.set_position(x.get_position() + glm::vec2{velocity, 0.f});

    window_key_process(window);
    renderer->get_light_manager()->update_buffers();

    custom_framebuffer.call([&] {
      custom_framebuffer.clear_color(0.f, 0.f, 0.f, 1.f);
      x.set_rotation(static_cast<GLfloat>(glfwGetTime()));

      // change rotation of Polygon by clockwise winding
      pol.set_rotation(-static_cast<GLfloat>(glfwGetTime()));

      // change rotation of Label by counter-clockwise winding
      // label.set_rotation(static_cast<GLfloat>(glfwGetTime()));

      label.initialize_label(
          font,
          std::to_string(glfwGetTime()).data(),
          label.get_position(),
          detail::drawable::default_color
      );
      // draw objects (TODO: no batch calls for now)
      x.draw(circle_shader, renderer);
      ring.draw(circle_shader, renderer);
      pol.draw(default_shader, renderer);
      rect.draw(default_shader, renderer);
      label.draw(text_shader, renderer);
    });

    custom_framebuffer.render_texture();

    // automatically bind and unbind framebuffer; this can be added to
    // other classes too; which guarantees to unbind in the end.
    fb->call([&] {
      // clear current framebuffer (might be default too)
      // this will apply Mexican filter used in movies.
      // fb->clear_color(1.0f, 0.95f, 0.4f, 1.0f);
      fb->clear_color(1.f, 1.f, 1.f, 1.f);
    });

    // with default framebuffer, this instruction won't affect current one.
    // if you are using custom framebuffers and not default, this call will not do anything
    fb->clear_color(1.0f, 1.0f, 1.0f, 1.f);

    // render the screen quad with the framebuffer's texture
    fb->render_texture();

    // swap buffers and poll IO events
    glfwSwapBuffers(window);
    glfwPollEvents();
  };

#ifdef __EMSCRIPTEN__
  auto sync_canvas_size = [&]() {
    const int css_w = EM_ASM_INT({ return Math.max(320, Math.round(window.innerWidth || 800)); });
    const int css_h = EM_ASM_INT({ return Math.max(240, Math.round(window.innerHeight || 600)); });
    const double dpr = std::clamp(EM_ASM_DOUBLE({ return window.devicePixelRatio || 1.0; }), 1.0, 2.0);
    const int w = std::max(320, static_cast<int>(std::lround(css_w * dpr)));
    const int h = std::max(240, static_cast<int>(std::lround(css_h * dpr)));
    glfwSetWindowSize(window, w, h);
    framebuffer_size_callback(window, w, h);
  };
  sync_canvas_size();
  emscripten_set_resize_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, nullptr, EM_FALSE,
    [](int, const EmscriptenUiEvent*, void*) -> EM_BOOL {
      if (!g_window) return EM_FALSE;
      const int css_w = EM_ASM_INT({ return Math.max(320, Math.round(window.innerWidth || 800)); });
      const int css_h = EM_ASM_INT({ return Math.max(240, Math.round(window.innerHeight || 600)); });
      const double dpr = std::clamp(EM_ASM_DOUBLE({ return window.devicePixelRatio || 1.0; }), 1.0, 2.0);
      const int w = std::max(320, static_cast<int>(std::lround(css_w * dpr)));
      const int h = std::max(240, static_cast<int>(std::lround(css_h * dpr)));
      glfwSetWindowSize(g_window, w, h);
      framebuffer_size_callback(g_window, w, h);
      return EM_TRUE;
    });
  emscripten_set_main_loop_arg(&emscripten_loop_thunk, &tick_frame, 0, 1);
#else
  while (!glfwWindowShouldClose(window)) {
    tick_frame();
  }
#endif
  glfwTerminate();
  return 0;
}

void window_key_process(GLFWwindow* window) {
  // camera movement
  float velocity { 2000.f * delta_time };
  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    renderer->get_camera()->set_position(renderer->get_camera()->get_camera_position() + glm::vec3(0.0f, velocity, 0.0f));
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    renderer->get_camera()->set_position(renderer->get_camera()->get_camera_position() - glm::vec3(0.0f, velocity, 0.0f));
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    renderer->get_camera()->set_position(renderer->get_camera()->get_camera_position() - glm::vec3(velocity, 0.f, 0.0f));
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    renderer->get_camera()->set_position(renderer->get_camera()->get_camera_position() + glm::vec3(velocity, 0.f, 0.0f));
  if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    renderer->get_camera()->set_position(renderer->get_camera()->get_camera_position() + glm::vec3(0.0f, 0.f, velocity));
  if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    renderer->get_camera()->set_position(renderer->get_camera()->get_camera_position() - glm::vec3(0.0f, 0.f, velocity));

  if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    renderer->get_light_manager()->get_point_light_mutable(
                                    renderer->get_light_manager()->get_point_lights().size() - 1
                                    ).get_position_mutable() += glm::vec2(0.0f, velocity);
  if(glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    renderer->get_light_manager()->get_point_light_mutable(
                                    renderer->get_light_manager()->get_point_lights().size() - 1
                                    ).get_position_mutable() -= glm::vec2(0.0f, velocity);
  if(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    renderer->get_light_manager()->get_point_light_mutable(
                                    renderer->get_light_manager()->get_point_lights().size() - 1
                                    ).get_position_mutable() -= glm::vec2(velocity, 0.f);
  if(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    renderer->get_light_manager()->get_point_light_mutable(
                                    renderer->get_light_manager()->get_point_lights().size() - 1
                                    ).get_position_mutable() += glm::vec2(velocity, 0.f);

  if(glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS)
    renderer->get_light_manager()->get_ambient_light_mutable().set_color(
        glm::vec4(1.f, 0.f, 0.f, 1.f)
    );

  if(glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
    renderer->get_light_manager()->get_ambient_light_mutable().set_color(
        glm::vec4(0.f, 0.f, 0.f, 1.f)
    );

  if(glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
    renderer->get_light_manager()->get_point_light_mutable(
        renderer->get_light_manager()->get_point_lights().size() - 1
        ).set_disabled(true);
  }

  if(glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS) {
    renderer->get_light_manager()->get_point_light_mutable(
                                     renderer->get_light_manager()->get_point_lights().size() - 1
                                     ).set_disabled(false);
  }
}

void window_scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
  (void)window;
  (void)xoffset;
  // there might be exceptions of this but we don't need xoffset for mouse wheel.
  if(yoffset > 0.f) {
    renderer->get_camera()->set_zoom_factor(renderer->get_camera()->get_zoom_factor() + 0.10f);
  } else if(yoffset < 0.f) {
    renderer->get_camera()->set_zoom_factor(std::max(0.10f, renderer->get_camera()->get_zoom_factor() - 0.10f));
  }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
  (void)window;
  if (width <= 0 || height <= 0 || !renderer) return;
  if (g_custom_fb) {
    g_custom_fb->resize(width, height);
  }
  // automatically resize both camera and framebuffer (default too)
  renderer->resize(width, height);
  if (g_custom_fb) {
    renderer->get_framebuffer()->set_additional_textures(std::vector {
      AdditionalTexturesInfo{1, "SecondaryTexture", g_custom_fb->get_color_buffer()}
    });
  }
}