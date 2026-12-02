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
#include "app/doomer.h"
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

#ifdef X11
	long event_mask = ButtonPressMask 
									| ButtonReleaseMask 
									| KeyPressMask 
									| KeyReleaseMask 
									| PointerMotionMask 
									| ExposureMask 
									| ClientMessage;

  XApp *app = XApp_init(&def_conf, "doomer", "doomer", event_mask, windowed);

	XApp_main(app);
#endif
#ifdef WAYLAND
	printf("wayland app.\n");
#endif
	return 0;
}
