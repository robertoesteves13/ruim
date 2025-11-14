#ifndef RUIM_GUI_TYPES
#define RUIM_GUI_TYPES

typedef struct ruim_surfaceEGL RuimSurfaceEGL;

typedef struct ruim_toplevel RuimToplevel;
typedef struct ruim_toplevelEvent RuimToplevelEvent;
typedef struct ruim_toplevelBackend RuimToplevelBackend;
typedef struct ruim_toplevelEventKey RuimToplevelEventKey;
typedef struct ruim_toplevelEventMouse RuimToplevelEventMouse;

typedef struct ruim_coordinates RuimCoordinates;
typedef struct ruim_coordinates RuimToplevelEventWindow;
typedef struct ruim_coordinates RuimToplevelEventRedraw;

typedef unsigned char RuimToplevelBackendType;
#define RUIM_TOPLEVEL_X11 ((RuimToplevelBackendType)1)
#define RUIM_TOPLEVEL_WAYLAND ((RuimToplevelBackendType)2)
#define RUIM_TOPLEVEL_QUARTZ ((RuimToplevelBackendType)3)
#define RUIM_TOPLEVEL_WIN32 ((RuimToplevelBackendType)4)

typedef unsigned char RuimToplevelType;
#define RUIM_TOPLEVEL_WINDOW ((RuimToplevelType)1)

typedef unsigned char RuimToplevelEventType;
#define RUIM_TOPLEVEL_EVENT_NOTHING ((RuimToplevelEventType)0)
#define RUIM_TOPLEVEL_EVENT_KEYUP ((RuimToplevelEventType)1)
#define RUIM_TOPLEVEL_EVENT_KEYDOWN ((RuimToplevelEventType)2)
#define RUIM_TOPLEVEL_EVENT_MOUSEUP ((RuimToplevelEventType)3)
#define RUIM_TOPLEVEL_EVENT_MOUSEDOWN ((RuimToplevelEventType)4)
#define RUIM_TOPLEVEL_EVENT_WINDOW ((RuimToplevelEventType)5)
#define RUIM_TOPLEVEL_EVENT_REDRAW ((RuimToplevelEventType)6)

#endif
