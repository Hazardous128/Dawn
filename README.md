# Dawn

Bar for Unix-like systems

## Config

Config file is placed in the user .config/hazard dir, the file name is dawn.lua

Default contents of this file are

```lua
-- ~/.config/coffeesys/dawn.lua
palette = {background = "#0f0f0f", accent     = "#b20000"}
elements = {panel_size = "20"}
keys = {reload = "r"}
icons = {term = "xterm &",menu = "jgmenu_run &", param = "xterm -e ee ~/.config/coffeesys/dawn.lua &", vol = "pavucontrol &"}
-- After saving changes press reload key to apply them
```

As provided in the code Changes can be applied by using Current `reload` key

## Compilation

This program is very compact and can be complied on *almost* any Unix-family sytyem, it can be complied easily using `make` command

```Makefile
PREFIX  ?= /usr/local
CC      ?= cc
CFLAGS  ?= -std=c99 -Wall -Wextra -O2
SRC      = dawn.c
BIN      = dawn
LUA_PKG := $(shell for v in lua-5.4 lua-5.3 lua-5.2 lua-5.1; do \
    if pkg-config --exists $$v 2>/dev/null; then echo $$v; break; fi; \
done)

all: $(BIN)

$(BIN): $(SRC)
	@if [ -z "$(LUA_PKG)" ]; then \
	    echo "  ERROR: Lua pkg-config file not found."; \
	    echo "  Try: pkg install lua54  (or lua53)"; \
	    exit 1; \
	fi
	@PKG_CFLAGS=`pkg-config --cflags x11 xft fontconfig freetype2 $(LUA_PKG)`; \
	PKG_LIBS=`pkg-config --libs x11 xft fontconfig freetype2 $(LUA_PKG)`; \
	OS=`uname -s`; \
	EXTRA=""; \
	RPATH=""; \
	case "$$OS" in \
	  SunOS)  EXTRA="-lsocket -lnsl"; RPATH="-Wl,-R/usr/X11/lib" ;; \
	  NetBSD) RPATH="-Wl,-R/usr/pkg/lib -Wl,-R/usr/X11R7/lib" ;; \
	  OpenBSD) RPATH="-Wl,-R/usr/local/lib -Wl,-R/usr/X11R6/lib" ;; \
	  Haiku)  EXTRA="-lnetwork" ;; \
	esac; \
	echo "  CC      $(CC)"; \
	echo "  CFLAGS  $(CFLAGS)"; \
	echo "  LUA     $(LUA_PKG)"; \
	echo "  X11     $$PKG_CFLAGS"; \
	echo "  LIBS    $$PKG_LIBS"; \
	echo "  EXTRA   $$EXTRA $$RPATH"; \
	$(CC) $(CFLAGS) $$PKG_CFLAGS $(SRC) -o $(BIN) $$PKG_LIBS $$RPATH $$EXTRA -lm

install: $(BIN)
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 $(BIN) $(DESTDIR)$(PREFIX)/bin/$(BIN)

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/$(BIN)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN)

.PHONY: all install uninstall run clean
```

else, if you cant use make you can just reconstruct this command from `Makefile.md` file.
