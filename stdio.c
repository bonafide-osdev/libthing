//              ---- stdio.c ----
// this source code (making up part of libthing)
// is copyright 2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "stdio.h"
#include "sys/os.h"
#include "extra/stdio_hooks.h"

#include "stdio_thing.h"

static const thing *default_thing = NULL;

static bool write(const void *data, size_t length){
	return thing_write_s(default_thing, data, length);
}

#define TURN 10 // (ms)

static bool can_read(void){
	return default_thing->stream_read != NULL || default_thing->stream_read_string != NULL;
}

static size_t try_read(void *data, size_t max){
	return can_read() ? thing_read_s(default_thing, data, max) : 0;
}

static size_t read(void *data, size_t max){
	if(max == 0 || !can_read()){
		return 0;
	}
	size_t length;
	while((length = thing_read_s(default_thing, data, max)) == 0){
		if(!thread_sleep(TURN)){
			yield(); // (NPM's doesn't)
		}
	}
	return length;
}

static const stdio_hooks thing_hooks = { .write = write, .read = read, .try_read = try_read };

void __libc_set_default_output(const thing *t){
	fflush(stdout); // (what's printed already goes where it was going to)
	default_thing = t;
	__libc_set_stdio((t == NULL) ? NULL : &thing_hooks);
}

void stdio_thing_closed(const thing *t){
	if(t == default_thing){
		__libc_set_default_output(NULL);
	}
}
