#ifndef RUIM_GUI_WINDOW
#define RUIM_GUI_WINDOW

#include <xcb/xcb.h>

typedef enum {
  RUIM_TOPLEVEL_X11 = 1,
  RUIM_TOPLEVEL_WAYLAND = 2,
  RUIM_TOPLEVEL_COCOA = 3,
  RUIM_TOPLEVEL_WIN32 = 4
} RuimToplevelBackendType;

typedef struct {
  RuimToplevelBackendType type;
  void *data;
} RuimToplevelBackend;

int RuimToplevelBackendInit(RuimToplevelBackend *backend);
int RuimToplevelBackendDeinit(RuimToplevelBackend *backend);

typedef enum { RUIM_TOPLEVEL_WINDOW = 1 } RuimToplevelType;

typedef enum {
  RUIM_TOPLEVEL_EVENT_KEYUP,
  RUIM_TOPLEVEL_EVENT_KEYDOWN,
  RUIM_TOPLEVEL_EVENT_MOUSEUP,
  RUIM_TOPLEVEL_EVENT_MOUSEDOWN,
  RUIM_TOPLEVEL_EVENT_WINDOW,
  RUIM_TOPLEVEL_EVENT_REDRAW
} RuimToplevelEventType;

typedef struct {
  uint32_t keycode;
} RuimToplevelEventKey;

typedef struct {
  uint32_t keycode;
  uint16_t x;
  uint16_t y;
} RuimToplevelEventMouse;

struct ruim_coordinates {
  uint16_t x;
  uint16_t y;
  uint16_t width;
  uint16_t height;
};

typedef struct ruim_coordinates RuimToplevelEventWindow;
typedef struct ruim_coordinates RuimToplevelEventRedraw;

typedef struct {
  RuimToplevelEventType type;
  union {
    RuimToplevelEventWindow window;
    RuimToplevelEventRedraw redraw;
    RuimToplevelEventKey key;
    RuimToplevelEventMouse mouse;
  } data;
} RuimToplevelEvent;

typedef struct {
  RuimToplevelType type;
  RuimToplevelBackend *backend;

  void *data;
} RuimToplevel;

int RuimToplevelCreate(RuimToplevel *toplevel, RuimToplevelType type);
int RuimToplevelDestroy(RuimToplevel *toplevel);

int RuimToplevelDisplay(RuimToplevel *toplevel);

int RuimToplevelPoll(RuimToplevel *toplevel, RuimToplevelEvent *event);

#endif
