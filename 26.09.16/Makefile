PREFIX = /usr/local
CC     = cc
CFLAGS = -std=c99 -Wall -Wextra -O2

UNAME_S := $(shell uname -s)

X11INC = $(shell pkg-config --cflags x11 xft fontconfig freetype2 lua53 2>/dev/null || pkg-config --cflags x11 xft fontconfig freetype2 lua 2>/dev/null)
X11LIB = $(shell pkg-config --libs x11 xft fontconfig freetype2 lua53 2>/dev/null || pkg-config --libs x11 xft fontconfig freetype2 lua 2>/dev/null)
RPATH  =
EXTRA_LIBS = -lm

ifeq ($(UNAME_S),NetBSD)
    export PKG_CONFIG_PATH = /usr/pkg/lib/pkgconfig:/usr/pkg/share/pkgconfig:/usr/X11R7/lib/pkgconfig
    X11INC = $(shell pkg-config --cflags x11 xft fontconfig freetype2 lua53 2>/dev/null || pkg-config --cflags x11 xft fontconfig freetype2 lua 2>/dev/null)
    X11LIB = $(shell pkg-config --libs x11 xft fontconfig freetype2 lua53 2>/dev/null || pkg-config --libs x11 xft fontconfig freetype2 lua 2>/dev/null)
    RPATH  = -Wl,-R/usr/pkg/lib -Wl,-R/usr/X11R7/lib
endif

ifeq ($(UNAME_S),OpenBSD)
    export PKG_CONFIG_PATH = /usr/local/lib/pkgconfig:/usr/X11R6/lib/pkgconfig
    X11INC = $(shell pkg-config --cflags x11 xft fontconfig freetype2 lua53 2>/dev/null || pkg-config --cflags x11 xft fontconfig freetype2 lua 2>/dev/null)
    X11LIB = $(shell pkg-config --libs x11 xft fontconfig freetype2 lua53 2>/dev/null || pkg-config --libs x11 xft fontconfig freetype2 lua 2>/dev/null)
    RPATH  = -Wl,-R/usr/local/lib -Wl,-R/usr/X11R6/lib
endif

ifeq ($(UNAME_S),SunOS)
    export PKG_CONFIG_PATH = /usr/lib/pkgconfig:/usr/X11/lib/pkgconfig:/idg/lib/pkgconfig
    EXTRA_LIBS += -lsocket -lnsl
    RPATH  = -Wl,-R/usr/X11/lib
endif

ifeq ($(UNAME_S),Haiku)
    EXTRA_LIBS += -lnetwork -lroot
endif

CPPFLAGS = $(X11INC)
LDFLAGS  = $(X11LIB) $(RPATH) $(EXTRA_LIBS)

all: mugb

mugb: Mugbar.c
	$(CC) $(CFLAGS) $(CPPFLAGS) Mugbar.c -o mugb $(LDFLAGS)

run: mugb
	./mugb

clean:
	rm -f mugb

.PHONY: all run clean
