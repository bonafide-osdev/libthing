#ifndef libthing_h
#define libthing_h

#include "types.h"

// These are functions which do stuff to things :-P
// To open a thing you have to ask the right library to give you a thing

struct _thing;
typedef struct _thing thing;

// Can the thing be buffered?
bool thing_buffered(thing * t);

// The size of a thing, or -1 if it is a stream
size_t thing_size(thing * t);

// Seek a thing, and return true if it succeeded (if size == -1 it'll fail)
bool thing_seek(thing * t, off_t pos);

// Read from a thing
size_t thing_read(thing * t, void * buffer, size_t size);

// Write to a thing
size_t thing_write(thing * t, const void * buffer, size_t size);

// Close a thing
void thing_close(thing * t);

// Duplicate a thing - return NULL if it failed
thing * thing_duplicate(thing * t);

// Send a thing to another process.
// If it succeeds, the original thing will be invalid.
// If it fails, it will still be valid.
// The receiving process should be expecting to call thing_receive
// (so send an IPC beforehand that will tell it to receive it)
// If it fails, thing_receive should fail gracefully as well
bool thing_send(thing * t, thread_num receiver);

// Receive a thing from another process.
// You need to be sure that the next IPC you get from that process will be
// from thing_send. So have the sender send an IPC that tells you it's about
// to call thing_send. Then call this when you get that IPC.
// Returns NULL if it failed
thing * thing_receive(thread_num sender);

#endif
