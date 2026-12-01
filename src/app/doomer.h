#ifndef DOOMER_H
#define DOOMER_H

// This is a main file (dommer/(.c, .h)) where it checks what Window System is installed on machine and by this information uses different method for scrabbing image from screen and providing it to application for zooming.

#include "../util/la.h"
#include "navigation.h"
#include <X11/Xlib.h>
#include <wlroots-0.21/wlr/types/wlr_output.h>

typedef enum _WM
{
	X11,
	WAYLAND,
} WM;

/*
 * Structural abstraction of a captured full-screen image.
 * This unifies image data obtained either from XImage in X11 or from wlr_output in Wayland. 
 * For getting image data from X11 used XImage
 * from wayland: wlr_ext_image_capture_source_v1
 */
typedef struct _Image
{
	// empty.
	
	struct _Image*(*create)            ();
	struct _Image (*image_from_X11)    (XImage *);
	struct _Image (*image_from_wayland)(struct wlr_output *);
	void          (*destroy)           (struct _Image*);
} Image;

void zoom_in(unsigned int state, long control_mask, Flashlight *flashlight, Camera *camera, Config config, Mouse mouse);
void zoom_out(unsigned int state, long control_mask, Flashlight *flashlight, Camera *camera, Config config, Mouse mouse);

WM get_WM();

#endif // DOOMER_H
