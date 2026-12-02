#ifndef X11_BACKEND
#define X11_BACKEND

#include <GL/gl.h>
#include <GL/glx.h>
#include <X11/Xlib.h>
#include <X11/Xlibint.h>
#include <X11/Xutil.h>
#include <X11/cursorfont.h>
#include <X11/extensions/Xrandr.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#include "../../../app/config.h"
#include "../../../app/shader.h"
#include "../../../app/navigation.h"
#include "X11_screenshot.h"

/*********************** MAIN ************************/

typedef struct _GL_Backend
{
  GLuint vao, vbo, ebo, texture;
  GLuint shader_program;
	
	void (*delete_buffers)(struct _GL_Backend*);
	void (*log)(char*, ...);
} GL_Backend;


void gl_log(char *fmt, ...);
void gl_delete_buffers(GL_Backend *backend);



// I dont know how to name it properly, but XApp seems pretty enough
typedef struct _XApp
{
  Config         *config;
  Shader         *vert;
  Shader         *frag;
  Display        *display;
  Window          root_window;
  Window          window;						// NOTE: some of this fields seems useless
  Window          tracking_window; 
  X11_screenshot *screenshot;
  GL_Backend     *gl_backend;
  Atom            delete_message;

  int screen;
  int width, height;
  short rate;

	bool windowed;

  struct _XApp*      (*init)                  (Config*, char*, char*, long, bool);
  struct GL_Backend* (*gl_init)               (int, int, Display*, Window, XVisualInfo*, Shader*, Shader*, X11_screenshot*);
  void               (*destroy)               (struct _XApp*);
 
	// hardcoded key functions
	// TODO: come up with a good realization of key press handling
	// I know its looks so ugly
	void							 (*key_press_handler)     (XEvent, Camera*, Flashlight*, Config, Mouse*, bool*, void (*on_equal_key_press_func)(unsigned int, long, Flashlight*, Camera*, Config, Mouse), void (*on_minus_key_press_func)(unsigned int, long, Flashlight*, Camera*, Config, Mouse));
	void							 (*button_press_handler)  (XEvent, Mouse*, Camera*, Flashlight*, Config, void        (*on_button_4_press_func) (unsigned int, long, Flashlight*, Camera*, Config, Mouse), void (*on_button_5_press_func) (unsigned int, long, Flashlight*, Camera*, Config, Mouse));
	void							 (*button_release_handler)(XEvent, Mouse*);
	// Im not sure about this function but ok
	void							 (*motion_notify_handler) (XEvent, Mouse*, Camera*, short);
	void							 (*client_message)				(XEvent, unsigned long, bool*);
	void							 (*event_loop)						(struct _XApp*, Camera*, Mouse*, Flashlight*, Config, double, bool, bool, bool);

	void							 (*main)									(struct _XApp*);

  void               (*draw)                  (XImage, Camera, Mouse, Flashlight, GLuint, GLuint, GLuint, vec2f, bool);
  int                (*error_handler)         (Display*, XErrorEvent*);

	void							 (*log)					          (char*, ...);
} XApp;


XApp       *XApp_init(Config *config, char *name, char *c_class, long event_mask, bool windowed);
GL_Backend *XApp_gl_init(int w, int h, Display *display, Window window, XVisualInfo *visual_info, Shader *vert, Shader *frag, X11_screenshot *X11_screenshot);
void        XApp_destroy(XApp* app);
void				XApp_key_press_handler(XEvent event, Camera *camera, Flashlight *flashlight, Config config, Mouse *mouse, bool *quitting, 
																	 void (*on_equal_key_press_func)(unsigned int, long, Flashlight*, Camera*, Config, Mouse), 
																	 void (*on_minus_key_press_func)(unsigned int, long, Flashlight*, Camera*, Config, Mouse));
void				XApp_button_press_handler(XEvent event, Mouse *mouse, Camera *camera, Flashlight *flashlight, Config config, 
																			void (*on_button_4_press_func)(unsigned int, long, Flashlight*, Camera*, Config, Mouse), 
																			void (*on_button_5_press_func)(unsigned int, long, Flashlight*, Camera*, Config, Mouse));
void				XApp_button_release_handler(XEvent event, Mouse *mouse);
void				XApp_motion_notify_handler(XEvent event, Mouse *mouse, Camera *camera, short rate);
void				XApp_client_message(XEvent event, unsigned long delete_message, bool *quitting);
void				XApp_event_loop(XApp *app, Camera *camera, Mouse *mouse, Flashlight *flashlight, Config def_conf, double dt, bool quitting, bool windowed, bool mirror);
void				XApp_main(XApp *app);
void        XApp_draw(XImage image, Camera camera, Mouse mouse, Flashlight flashlight, GLuint shader_program, GLuint vao, GLuint texture, vec2f window_size, bool mirror);
int         XApp_error_handler(Display *display, XErrorEvent *error_event);
void        XApp_log(char *fmt, ...);
GL_Backend *XApp_gl_init(int w, int h, Display *display, Window window, XVisualInfo *visual_info, Shader *vert, Shader *frag, X11_screenshot *X11_screenshot);
void XApp_log(char *fmt, ...);


/*********************** UTILITIES ************************/

vec2f get_cursor_position(Display *display);
Window select_window(Display *display);
void X_log(char *name, char *fmt, va_list ap);

#endif // X11_BACKEND
