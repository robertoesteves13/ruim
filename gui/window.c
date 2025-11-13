#include "gui/window.h"
#include "gui/renderer.h"
#include "internal/utils.h"

#include <unistd.h>

#include <stdio.h>
#include <stdlib.h>
#include <xcb/xcb.h>
#include <xcb/xproto.h>

void handle_xcb_errors(xcb_generic_event_t *event) {
  xcb_generic_error_t *error;
  if (event->response_type == 0) {
    error = (xcb_generic_error_t *)event;
    fprintf(stderr, "Asynchronous XCB error: %d\n", error->error_code);

    switch (error->error_code) {
    case XCB_WINDOW:
      crash_error("Invalid window error\n");
    case XCB_PIXMAP:
      crash_error("Invalid pixmap error\n");
    case XCB_ATOM:
      crash_error("Invalid atom error\n");
    case XCB_VALUE:
      crash_error("Invalid value error\n");
    case XCB_MATCH:
      crash_error("Match error (incompatible parameters)\n");
    case XCB_DRAWABLE:
      crash_error("Invalid drawable error\n");
    case XCB_ACCESS:
      crash_error("Access denied error\n");
    case XCB_ALLOC:
      crash_error("Resource allocation error\n");
    default:
      crash_error("Unknown error\n");
    }
  }
}

/*
 * TODO(roberto): create allocator interface for custom allocators
 */

int RuimToplevelBackendInit(RuimToplevelBackend *backend) {
  int error;
  if (backend == NULL) {
    crash_error("some crash");
  }

  if (backend->type == 0) {
    /* TODO: select default one based on platform */
    backend->type = RUIM_TOPLEVEL_X11;
  }

  switch (backend->type) {
  case RUIM_TOPLEVEL_X11: {
    struct backend_x11 *x11;
    xcb_screen_iterator_t iter;

    x11 = (struct backend_x11 *)malloc(sizeof(struct backend_x11));
    x11->connection = xcb_connect(NULL, &x11->screen_num);
    if ((error = xcb_connection_has_error(x11->connection)) != 0) {
      return error;
    }

    x11->setup = xcb_get_setup(x11->connection);
    iter = xcb_setup_roots_iterator(x11->setup);
    x11->screen = iter.data;

    backend->data = (void *)x11;
  } break;
  default:
    printf("%d\n", backend->type);
    crash_error("some crash");
  }

  return 0;
}

int RuimToplevelBackendDeinit(RuimToplevelBackend *backend) {
  if (backend == NULL || backend->type == 0) {
    crash_error("some crash");
  }

  switch (backend->type) {
  case RUIM_TOPLEVEL_X11: {
    struct backend_x11 *x11 = (struct backend_x11 *)backend->data;
    xcb_disconnect(x11->connection);
  } break;
  default:
    crash_error("some crash");
  }

  free(backend->data);
  return 0;
}

int RuimToplevelCreate(RuimToplevel *toplevel, RuimToplevelType type) {
  if (type && type != RUIM_TOPLEVEL_WINDOW) {
    crash_error("some crash");
  }

  if (toplevel->backend == NULL) {
    crash_error("some crash");
  }

  switch (toplevel->backend->type) {
  case RUIM_TOPLEVEL_X11: {
    int error;
    struct backend_x11 *x11_backend;
    struct toplevel_x11 *x11_toplevel;

    x11_toplevel = (struct toplevel_x11 *)malloc(sizeof(struct toplevel_x11));
    x11_toplevel->event_values = (uint32_t *)malloc(sizeof(uint32_t) * 2);
    x11_backend = (struct backend_x11 *)toplevel->backend->data;
    if ((error = xcb_connection_has_error(x11_backend->connection)) != 0) {
      return error;
    }

    x11_toplevel->window = xcb_generate_id(x11_backend->connection);
    x11_toplevel->event_mask = XCB_CW_BACK_PIXEL | XCB_CW_EVENT_MASK;
    x11_toplevel->event_values[0] = x11_backend->screen->white_pixel;
    x11_toplevel->event_values[1] =
        XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_BUTTON_PRESS |
        XCB_EVENT_MASK_KEY_PRESS | XCB_EVENT_MASK_STRUCTURE_NOTIFY;

    xcb_create_window(x11_backend->connection, XCB_COPY_FROM_PARENT,
                      x11_toplevel->window, x11_backend->screen->root, 0, 0,
                      150, 150, 10, XCB_WINDOW_CLASS_INPUT_OUTPUT,
                      x11_backend->screen->root_visual,
                      x11_toplevel->event_mask, x11_toplevel->event_values);

    toplevel->data = (void *)x11_toplevel;
  } break;
  default:
    crash_error("some crash");
  }

  return 0;
}

int RuimToplevelDisplay(RuimToplevel *toplevel) {
  if (toplevel == NULL) {
    crash_error("some crash");
  }

  switch (toplevel->backend->type) {
  case RUIM_TOPLEVEL_X11: {
    struct backend_x11 *x11_backend =
        (struct backend_x11 *)toplevel->backend->data;
    struct toplevel_x11 *x11_toplevel = (struct toplevel_x11 *)toplevel->data;

    xcb_map_window(x11_backend->connection, x11_toplevel->window);
    /* FIXME(roberto): decide where to flush the connection */
    xcb_flush(x11_backend->connection);
  } break;
  default:
    crash_error("some crash");
  }

  return 0;
}

int RuimToplevelPoll(RuimToplevel *toplevel, RuimToplevelEvent *event) {
  switch (toplevel->backend->type) {
  case RUIM_TOPLEVEL_X11: {
    struct backend_x11 *x11_backend =
        (struct backend_x11 *)toplevel->backend->data;
    xcb_generic_event_t *x11_event;
    x11_event = xcb_poll_for_event(x11_backend->connection);

    if (x11_event != NULL) {
      switch (x11_event->response_type & ~0x80) {
      case XCB_EXPOSE: {
        RuimToplevelEventRedraw redraw;
        xcb_configure_notify_event_t *cfg =
            (xcb_configure_notify_event_t *)x11_event;

        event->type = RUIM_TOPLEVEL_EVENT_REDRAW;
        redraw.width = cfg->width;
        redraw.height = cfg->height;
        redraw.x = cfg->x;
        redraw.y = cfg->y;

        event->data.redraw = redraw;
      } break;
      case XCB_KEY_PRESS: {
        xcb_key_press_event_t *key = (xcb_key_press_event_t *)x11_event;

        event->type = RUIM_TOPLEVEL_EVENT_KEYDOWN;
        event->data.mouse.keycode = key->state;
        event->data.mouse.x = key->event_x;
        event->data.mouse.y = key->event_y;
      } break;
      case XCB_KEY_RELEASE: {
        xcb_key_release_event_t *key = (xcb_key_press_event_t *)x11_event;

        event->type = RUIM_TOPLEVEL_EVENT_KEYUP;
        event->data.mouse.keycode = key->state;
        event->data.mouse.x = key->event_x;
        event->data.mouse.y = key->event_y;
      } break;
      case XCB_BUTTON_PRESS: {
        xcb_button_press_event_t *button =
            (xcb_button_press_event_t *)x11_event;

        event->type = RUIM_TOPLEVEL_EVENT_MOUSEDOWN;
        event->data.mouse.keycode = button->state;
        event->data.mouse.x = button->event_x;
        event->data.mouse.y = button->event_y;
      } break;
      case XCB_BUTTON_RELEASE: {
        xcb_button_release_event_t *button =
            (xcb_button_press_event_t *)x11_event;

        event->type = RUIM_TOPLEVEL_EVENT_MOUSEUP;
        event->data.mouse.keycode = button->state;
        event->data.mouse.x = button->event_x;
        event->data.mouse.y = button->event_y;
      } break;
      case XCB_CONFIGURE_NOTIFY: {
        xcb_configure_notify_event_t *cfg =
            (xcb_configure_notify_event_t *)x11_event;

        event->type = RUIM_TOPLEVEL_EVENT_WINDOW;
        event->data.window.width = cfg->width;
        event->data.window.height = cfg->height;
        event->data.window.x = cfg->x;
        event->data.window.y = cfg->y;
      } break;
      default:
        break;
      }
    } else {
      handle_xcb_errors(x11_event);
    }

    free(x11_event);
  } break;
  default:
    crash_error("some crash");
  }

  return 0;
}

int RuimToplevelDestroy(RuimToplevel *toplevel) {
  if (toplevel == NULL) {
    crash_error("some crash");
  }

  switch (toplevel->type) {
  case RUIM_TOPLEVEL_X11: {
    free(toplevel->data);
  } break;
  default:
    crash_error("some crash");
  }

  return 0;
}
