CFLAGS=-std=c17 -g -fno-common -Wall -Wextra -Wpedantic
APP_DIR 				 = src/app
UTIL_DIR				 = src/util
X11_BACKEND_DIR  = $(APP_DIR)/backend/X11
X11_HEADER_FILES = $(X11_BACKEND_DIR)/X11_backend.h $(X11_BACKEND_DIR)/X11_screenshot.h
X11_SRC_FILES    = $(X11_BACKEND_DIR)/X11_backend.c $(X11_BACKEND_DIR)/X11_screenshot.c

WAYLAND_BACKEND_DIR = $(APP_DIR)/backend/wayland
WAYLAND_HEADER_FILES = $(WAYLAND_BACKEND_DIR)/wayland_backend.h
WAYLAND_SRC_FILES = $(WAYLAND_BACKEND_DIR)/wayland_backend.c

HEADER_FILES     = $(UTIL_DIR)/la.h $(APP_DIR)/config.h $(APP_DIR)/navigation.h $(UTIL_DIR)/file_io.h $(APP_DIR)/shader.h $(APP_DIR)/doomer.h
SRC_FILES        = $(UTIL_DIR)/la.c $(APP_DIR)/config.c $(APP_DIR)/navigation.c $(UTIL_DIR)/file_io.c $(APP_DIR)/shader.c $(APP_DIR)/doomer.c src/main.c
WINDOW_PROTOCOL  = $(XDG_SESSION_TYPE)

ifeq ($(WINDOW_PROTOCOL),wayland)
	CFLAGS +=-DWAYLAND -DWLR_USE_UNSTABLE -I/usr/local/include/wlroots-0.21 -I/usr/include/pixman-1 
	LFLAGS := -Wl,-rpath,/usr/local/lib -lwlroots-0.21 -lwayland-server -lwayland-client -lpixman-1 -lGL -lm
	HEADER_FILES += $(WAYLAND_HEADER_FILES)
	SRC_FILES += $(WAYLAND_SRC_FILES)
else
	CFLAGS +=-DX11
	LFLAGS := -lGL -lXext -lXrandr -lX11 -lm  
	HEADER_FILES += $(X11_HEADER_FILES)
	SRC_FILES += $(X11_SRC_FILES)
endif

doomer: clean
	@echo $(WINDOW_PROTOCOL)
	gcc -o doomer $(CFLAGS) $(HEADER_FILES) $(SRC_FILES) $(LFLAGS)

install:
	@echo "Installing doomer..."
	@cp doomer /usr/local/bin/
	@echo "Done."

uninstall:
	@echo "Uninstalling doomer..."
	@rm /usr/local/bin/doomer
	@echo "Done."

clean:
	@# copied from stack overflow and I cant remember where is it... 	
	-@rm -f doomer *.o 2>/dev/null || true

.PHONY: clean
