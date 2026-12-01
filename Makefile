CFLAGS=-std=c17 -g -fno-common -Wall -Wextra -Wpedantic -I/usr/local/include/wlroots-0.21 -I/usr/include/pixman-1
LFLAGS=-Wl,-rpath,/usr/local/lib -lwlroots-0.21 -lwayland-server -lpixman-1 -lGL -lXext -lXrandr -lX11 -lm 
APP_DIR 				 = src/app
UTIL_DIR				 = src/util
X11_BACKEND_DIR  = $(APP_DIR)/backend/X11
X11_HEADER_FILES = $(X11_BACKEND_DIR)/X11_backend.h $(X11_BACKEND_DIR)/X11_screenshot.h
X11_SRC_FILES    = $(X11_BACKEND_DIR)/X11_backend.c $(X11_BACKEND_DIR)/X11_screenshot.c
HEADER_FILES     = $(UTIL_DIR)/la.h $(APP_DIR)/config.h $(APP_DIR)/navigation.h $(X11_HEADER_FILES) $(UTIL_DIR)/file_io.h $(APP_DIR)/shader.h $(APP_DIR)/doomer.h
SRC_FILES        = $(UTIL_DIR)/la.c $(APP_DIR)/config.c $(APP_DIR)/navigation.c $(X11_SRC_FILES) $(UTIL_DIR)/file_io.c $(APP_DIR)/shader.c $(APP_DIR)/doomer.c src/main.c

doomer: clean
	@#TODO: make checker for dependencies
	gcc -o doomer -DWLR_USE_UNSTABLE $(CFLAGS) $(HEADER_FILES) $(SRC_FILES) $(LFLAGS)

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
