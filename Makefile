# libthing: functions that do stuff to things (a common interface to
# streams and files), a library programs link
C_CODE = libthing.c
CLEAN = libthing.a

all: libthing.a

LIB_NAME = libthing

INSTALL_LIBS = libthing.a
# libthing.h and libthing_backend.h are in lib's include (svn r327)
INSTALL_HEADERS = libthing_defaults.h

CFLAGS += -I$(STAGING)/include

include $(BUILD_HELPERS)/Makefile.common
