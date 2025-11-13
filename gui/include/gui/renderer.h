#ifndef RUIM_GUI_RENDERER
#define RUIM_GUI_RENDERER

#include <EGL/egl.h>
#include <EGL/eglplatform.h>
#include <GLES2/gl2.h>

#include "gui/types.h"

struct ruim_surfaceEGL {
  EGLDisplay display;
  EGLSurface surface;
  EGLContext context;
};

RuimSurfaceEGL RuimInitEGL(RuimToplevel *toplevel);
void RuimDeinitEGL(RuimSurfaceEGL *eglCtx);

#endif
