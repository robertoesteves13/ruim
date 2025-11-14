#ifndef RUIM_GUI_RENDERER
#define RUIM_GUI_RENDERER

#include "gui/types.h"

#define RENDERER_EGL /* TODO(roberto): temporary */
#ifdef RENDERER_EGL

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

struct ruim_surfaceEGL {
  EGLDisplay display;
  EGLSurface surface;
  EGLContext context;
};

void RuimInitEGL(RuimToplevel *toplevel);

EGLBoolean RuimSwapEGL(RuimToplevel *toplevel);

void RuimDeinitEGL(RuimSurfaceEGL *eglCtx);

struct ruim_rendererGLES {
  GLuint VBO, VAO, shaderProgram;
};

struct ruim_rendererGLES RuimSetupGLES(void);
void RuimResizeGLES(struct ruim_rendererGLES *renderer,
                    RuimToplevelEvent *event);

void RuimRenderGLES(struct ruim_rendererGLES *renderer);

#endif

#endif
