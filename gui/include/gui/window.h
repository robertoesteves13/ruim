#ifndef RUIM_GUI_WINDOW
#define RUIM_GUI_WINDOW

#include "renderer.h"

#include <xcb/xcb.h>

struct ruim_toplevelBackend {
  RuimToplevelBackendType type;
  void *data;
};

int RuimToplevelBackendInit(RuimToplevelBackend *backend);
int RuimToplevelBackendDeinit(RuimToplevelBackend *backend);

struct ruim_toplevelEventKey {
  uint32_t keycode;
};

struct ruim_toplevelEventMouse {
  uint32_t keycode;
  uint16_t x;
  uint16_t y;
};

struct ruim_coordinates {
  uint16_t x;
  uint16_t y;
  uint16_t width;
  uint16_t height;
};

struct ruim_toplevelEvent {
  RuimToplevelEventType type;
  union {
    RuimToplevelEventWindow window;
    RuimToplevelEventRedraw redraw;
    RuimToplevelEventKey key;
    RuimToplevelEventMouse mouse;
  } data;
};

struct ruim_toplevel {
  RuimToplevelType type;
  RuimToplevelBackend *backend;

  void *data;
};

int RuimToplevelCreate(RuimToplevel *toplevel, RuimToplevelType type);
int RuimToplevelDestroy(RuimToplevel *toplevel);

int RuimToplevelDisplay(RuimToplevel *toplevel);

int RuimToplevelPoll(RuimToplevel *toplevel, RuimToplevelEvent *event);

/*
 * Internal code
 * TODO(roberto): expose it to public later
 * TODO(roberto): improve error handling for X11
 * (https://xcb.freedesktop.org/PublicApi/#xcb_connection_has_error)
 */

struct backend_x11 {
  const xcb_setup_t *setup;
  xcb_screen_t *screen;
  xcb_connection_t *connection;
  RuimSurfaceEGL surface;
  int screen_num;
};

struct toplevel_x11 {
  uint32_t event_mask;
  uint32_t *event_values;
  xcb_window_t window;
};

#endif
