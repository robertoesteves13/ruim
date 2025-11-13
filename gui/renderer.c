#include "gui/renderer.h"
#include "gui/window.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* Get human-readable EGL error string */
const char *egl_error_string(EGLint error) {
  switch (error) {
  case EGL_SUCCESS:
    return "EGL_SUCCESS";
  case EGL_NOT_INITIALIZED:
    return "EGL_NOT_INITIALIZED";
  case EGL_BAD_ACCESS:
    return "EGL_BAD_ACCESS";
  case EGL_BAD_ALLOC:
    return "EGL_BAD_ALLOC";
  case EGL_BAD_ATTRIBUTE:
    return "EGL_BAD_ATTRIBUTE";
  case EGL_BAD_CONFIG:
    return "EGL_BAD_CONFIG";
  case EGL_BAD_CONTEXT:
    return "EGL_BAD_CONTEXT";
  case EGL_BAD_CURRENT_SURFACE:
    return "EGL_BAD_CURRENT_SURFACE";
  case EGL_BAD_DISPLAY:
    return "EGL_BAD_DISPLAY";
  case EGL_BAD_MATCH:
    return "EGL_BAD_MATCH";
  case EGL_BAD_NATIVE_PIXMAP:
    return "EGL_BAD_NATIVE_PIXMAP";
  case EGL_BAD_NATIVE_WINDOW:
    return "EGL_BAD_NATIVE_WINDOW";
  case EGL_BAD_PARAMETER:
    return "EGL_BAD_PARAMETER";
  case EGL_BAD_SURFACE:
    return "EGL_BAD_SURFACE";
  case EGL_CONTEXT_LOST:
    return "EGL_CONTEXT_LOST";
  default:
    return "UNKNOWN_EGL_ERROR";
  }
}

/* Crash with EGL error information
 * */
void crash_egl(const char *expr, const char *file, int line) {
  EGLint error = eglGetError();
  fprintf(stderr, "EGL Error at %s:%d\n", file, line);
  fprintf(stderr, "Expression: %s\n", expr);
  fprintf(stderr, "Error code: 0x%x (%s)\n", error, egl_error_string(error));
  abort();
}

/* Macro for checking EGL boolean returns (EGL_TRUE/EGL_FALSE) */
#define assert_egl(expr)                                                       \
  do {                                                                         \
    if (!(expr))                                                               \
      crash_egl(#expr, __FILE__, __LINE__);                                    \
  } while (0)

RuimSurfaceEGL RuimInitEGL(RuimToplevel *toplevel) {
  RuimSurfaceEGL ruimSurface;
  EGLint version_major, version_minor;
  EGLConfig config;
  EGLint num_config;
  EGLint queriedRenderBuffer;
  struct toplevel_x11 *x11_toplevel = (struct toplevel_x11 *)toplevel->data;
  struct backend_x11 *x11_backend =
      (struct backend_x11 *)toplevel->backend->data;
  EGLint constraints[] = {
      EGL_SURFACE_TYPE,
      EGL_WINDOW_BIT,
      EGL_RENDERABLE_TYPE,
      EGL_OPENGL_ES2_BIT,
      EGL_RED_SIZE,
      8,
      EGL_GREEN_SIZE,
      8,
      EGL_BLUE_SIZE,
      8,
      EGL_ALPHA_SIZE,
      8,
      EGL_DEPTH_SIZE,
      24,
      EGL_NONE,
  };

  /* egl-contexts collect all state descriptions needed required for operation
   */
  EGLint ctxattr[] = {EGL_CONTEXT_MAJOR_VERSION,
                      2,
                      EGL_CONTEXT_MINOR_VERSION,
                      2,
                      EGL_CONTEXT_OPENGL_PROFILE_MASK,
                      EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
                      EGL_NONE};

  ruimSurface.display =
      eglGetDisplay((EGLNativeDisplayType *)x11_backend->connection);

  assert_egl(ruimSurface.display != EGL_NO_SURFACE);

  assert_egl(
      eglInitialize(ruimSurface.display, &version_major, &version_minor));
  ;
  assert_egl(eglChooseConfig(ruimSurface.display, constraints, &config, 1,
                             &num_config));
  assert_egl(eglBindAPI(EGL_OPENGL_ES_API));

  ruimSurface.surface =
      eglCreateWindowSurface(ruimSurface.display, config,
                             (EGLNativeWindowType)x11_toplevel->window, NULL);

  assert_egl(ruimSurface.surface != EGL_NO_SURFACE);
  ruimSurface.context =
      eglCreateContext(ruimSurface.display, config, EGL_NO_CONTEXT, ctxattr);
  assert_egl(ruimSurface.context != EGL_NO_CONTEXT);

  assert_egl(eglMakeCurrent(ruimSurface.display, ruimSurface.surface,
                            EGL_RENDER_BUFFER, &queriedRenderBuffer));
  assert_egl(eglSwapInterval(ruimSurface.display, 1));

  return ruimSurface;
}

void RuimDeinitEGL(RuimSurfaceEGL *eglCtx) {
  assert_egl(eglMakeCurrent(eglCtx->display, EGL_NO_SURFACE, EGL_NO_SURFACE,
                            EGL_NO_CONTEXT));
  assert_egl(eglDestroyContext(eglCtx->display, eglCtx->context));
  assert_egl(eglDestroySurface(eglCtx->display, eglCtx->surface));
  assert_egl(eglTerminate(eglCtx->display));
}
