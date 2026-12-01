#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glx.h>
#include <GL/glext.h>
#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/cursorfont.h>
#include <X11/extensions/Xrandr.h>
#include <linux/limits.h>
#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "app/config.h"
#include "util/la.h"
#include "app/navigation.h"
#include "app/doomer.h"
#include "app/shader.h"
#include "app/backend/X11/X11_screenshot.h"
#include "app/backend/X11/X11_backend.h"

int main(void)
{
  char *config_file = "config.txt";

  bool windowed = false;
  float delay_sec = 0.0;

  // TODO: implement application arguments

  Config def_conf = default_config;

  if (access(config_file, F_OK) == 0)
  {
    def_conf = config_load(config_file);
  }
  else
  {
    printf("%s doesn't exist. Using default values.\n", config_file);
  }

  printf("Using config: \n");
  config_print(def_conf, "default_config");

	WM wm = get_WM();

	if (wm == X11)
	{
		long event_mask = ButtonPressMask 
										| ButtonReleaseMask 
										| KeyPressMask 
										| KeyReleaseMask 
										| PointerMotionMask 
										| ExposureMask 
										| ClientMessage;
	
	  XApp *app = XApp_init(&def_conf, "doomer", "doomer", event_mask, windowed);
	
	  //app->gl_init       = XApp_gl_init;
	  //app->init          = XApp_init;
	  //app->draw          = XApp_draw;
	  //app->error_handler = XApp_error_handler;
	  //app->destroy       = XApp_destroy;
	
		//app->gl_backend->delete_buffers = gl_delete_buffers;
	
		Display *display           = app->display;
		Window window              = app->window;
		short rate                 = app->rate;
		X11_screenshot *screenshot = app->screenshot;
		Atom delete_message        = app->delete_message;
	
		GLuint vao            = app->gl_backend->vao;
		GLuint vbo            = app->gl_backend->vbo;
		GLuint texture        = app->gl_backend->texture;
		GLuint shader_program = app->gl_backend->shader_program;
	
	  bool quitting = false;
	
	  Camera *camera = calloc(1, sizeof(Camera));
	  camera->scale = 1.0;
	  vec2f pos = get_cursor_position(display);
	
	  Mouse *mouse = calloc(1, sizeof(Mouse));
	  mouse->curr = pos;
	  mouse->prev = pos;
	  Flashlight *flashlight = calloc(1, sizeof(Flashlight));
	  flashlight->is_enabled = false;
	  flashlight->radius = 200.0;
	  bool mirror = false;
	
	  float dt = 1.0 / rate;
	  Window origin_window;
	  int revert_to_return;
	  XGetInputFocus(display, &origin_window, &revert_to_return);
	
		XApp_event_loop(app, camera, mouse, flashlight, def_conf, dt, quitting, windowed, mirror);
	
	  printf("Freed allocated structures.\n");
	  XSetInputFocus(display, origin_window, RevertToParent, CurrentTime);
	  XSync(display, 0);
	
	
	  free(mouse);
	  free(camera);
	  free(flashlight);
	  XApp_destroy(app);
	}
}
