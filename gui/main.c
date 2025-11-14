#include "gui/renderer.h"
#define UTILS_IMPLEMENTATION
#include "internal/utils.h"

#include "gui/window.h"

#include <stdio.h>
#include <string.h>

void treat_xcb_error(int code) {
  switch (code) {

  case XCB_CONN_ERROR: {
    printf("Connection error\n");
  } break;
  case XCB_CONN_CLOSED_MEM_INSUFFICIENT: {
    printf("Memory insufficient error\n");
  } break;
  case XCB_CONN_CLOSED_REQ_LEN_EXCEED: {
    printf("Request length exceeded error\n");
  } break;
  case XCB_CONN_CLOSED_PARSE_ERR: {
    printf("Parse error\n");
  } break;
  case XCB_CONN_CLOSED_INVALID_SCREEN: {
    printf("Invalid Screen error\n");
  } break;
  }
}

int main(int argc, char **argv) {
  struct ruim_rendererGLES renderer;
  RuimToplevelBackend backend;
  RuimToplevel toplevel;
  RuimToplevelEvent event;
  int err;

  memset(&backend, 0, sizeof(backend));
  memset(&toplevel, 0, sizeof(toplevel));
  memset(&event, 0, sizeof(event));

  if ((err = RuimToplevelBackendInit(&backend)) != 0) {
    treat_xcb_error(err);
    return 1;
  }

  toplevel.backend = &backend;
  if ((err = RuimToplevelCreate(&toplevel, RUIM_TOPLEVEL_WINDOW)) != 0) {
    treat_xcb_error(err);
    return 1;
  }

  RuimToplevelDisplay(&toplevel);
  RuimInitEGL(&toplevel);
  renderer = RuimSetupGLES();

  while (!RuimToplevelPoll(&toplevel, &event)) {
    switch (event.type) {
    case RUIM_TOPLEVEL_EVENT_REDRAW: {
      RuimRenderGLES(&renderer);
      RuimSwapEGL(&toplevel);
    } break;
    case RUIM_TOPLEVEL_EVENT_WINDOW: {
      RuimResizeGLES(&renderer, &event);
    } break;
    case RUIM_TOPLEVEL_EVENT_MOUSEDOWN: {
    } break;
    case RUIM_TOPLEVEL_EVENT_NOTHING: {

    } break;
    }

    event.type = 0;
  }

  RuimToplevelDestroy(&toplevel);
  RuimToplevelBackendDeinit(&backend);

  return 0;
}
