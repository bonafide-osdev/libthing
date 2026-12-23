# libthing: read and write things, whatever they are
C_CODE = main.c stdio.c
CLEAN = libthing.a

all: libthing.a

LIB_NAME = libthing
SHARED_LIB = libthing
SHARED_DEPS = $(STAGING)/lib/libc.so

INSTALL_LIBS = libthing.a

# (thing/thing.h is in lib)
CFLAGS += $(LIBC_CFLAGS)

include $(BUILD_HELPERS)/Makefile.common
