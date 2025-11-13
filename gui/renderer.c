#include "renderer.h"
#include "window.h"

#include <stddef.h>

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
  eglInitialize(ruimSurface.display, &version_major, &version_minor);
  eglChooseConfig(ruimSurface.display, constraints, &config, 1, &num_config);
  eglBindAPI(EGL_OPENGL_ES_API);

  ruimSurface.surface =
      eglCreateWindowSurface(ruimSurface.display, config,
                             (EGLNativeWindowType)x11_toplevel->window, NULL);
  ruimSurface.context =
      eglCreateContext(ruimSurface.display, config, EGL_NO_CONTEXT, ctxattr);

  eglMakeCurrent(ruimSurface.display, ruimSurface.surface, EGL_RENDER_BUFFER,
                 &queriedRenderBuffer);
  eglSwapInterval(ruimSurface.display, 1);

  return ruimSurface;
}

void RuimDeinitEGL(RuimSurfaceEGL *eglCtx) {
  eglMakeCurrent(eglCtx->display, EGL_NO_SURFACE, EGL_NO_SURFACE,
                 EGL_NO_CONTEXT);
  eglDestroyContext(eglCtx->display, eglCtx->context);
  eglDestroySurface(eglCtx->display, eglCtx->surface);
  eglTerminate(eglCtx->display);
}
