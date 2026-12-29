//              ---- main.c ----
// this source code (making up part of libthing)
// is copyright 2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "stdlib.h"
#include "thing/thing.h"

#include "stdio_thing.h"

bool thing_close(thing *t){
	stdio_thing_closed(t);
	bool ok = (t->close == NULL) || t->close(t->cookie);
	free(t);
	return ok;
}

size_t thing_read_s(const thing *t, void *data, size_t max){
	if(max > 1 && t->stream_read_string != NULL){
		return t->stream_read_string(t->cookie, data, max);
	}
	size_t length = 0;
	while(length < max && t->stream_read != NULL){
		int c = t->stream_read(t->cookie);
		if(c == -1){
			break;
		}
		((char *)data)[length++] = c;
	}
	return length;
}

bool thing_write_s(const thing *t, const void *data, size_t length){
	if(t->stream_write_string != NULL){
		return t->stream_write_string(t->cookie, data, length);
	}
	bool ok = (t->stream_write != NULL);
	for(size_t i = 0; ok && i < length; i++){
		ok = t->stream_write(t->cookie, ((const char *)data)[i]);
	}
	return ok;
}

size_t thing_read_b(const thing *t, void *data, size_t max, size_2d pos){
	return (t->block_read == NULL) ? 0 : t->block_read(t->cookie, data, max, pos);
}

bool thing_write_b(const thing *t, const void *data, size_t length, size_2d pos){
	return t->block_write != NULL && t->block_write(t->cookie, data, length, pos);
}
