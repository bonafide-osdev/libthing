#ifndef libthing_backend_h
#define libthing_backend_h

#include "types.h"
#include "libthing.h"

// This is a set of file operations.
// Most file operations use a cookie. The cookie is not used by libthing
// but can contain whatever the back end wants it to. It will be
// passed to the back end for the next operation.

// These operations are optional. If you put any of them as NULL,
// they will be replaced by a default one which does nothing much.

struct thing_operations {
	// Find out if the thing can be buffered
	bool (*buffered)(void * cookie);

	// Get the size of a file - return -1 if not applicable
	size_t (*size)(void * cookie);

	// Seek in the file
	// Return false if it's not seekable
	bool (*seek)(void * cookie, off_t pos);

	// Read from a thing
	size_t (*read)(void * cookie, void * buffer, size_t size);

	// Write to a thing
	size_t (*write)(void * cookie, const void * buffer, size_t size);
		
	// Close a thing
	void (*close)(void * cookie);
	
	// Duplicate a thing - return NULL if it failed
	thing * (*duplicate)(void * cookie);
	
	// Prepare a thing for sending to another process
	// Also transfer the rights to the other process
	// The original thing will never be used again so free cookie
	// if you need to as if it had been closed
	// Return true for success or false for failure
	bool (*encode)(void * cookie, void ** data, size_t * size, pid_t receiver);
	
	// Free the memory used by *data in encode
	void (*finished_encode)(void * cookie, void * data, size_t size);
	
	// Receive a thing from another process
	// Return NULL if it failed
	thing * (*decode)(void * data, size_t size);
};

// Functions to register things and whatnot

// I wonder if there's a better way of doing this...
// (new types should go *before* end but after everything else)
typedef enum { thing_vfs, thing_console, thing_sock, thing_end } thing_type;

// Register a type of thing
// ops may be modified
void register_thing_type(thing_type type, struct thing_operations * ops);

// Make a new thing - returns NULL if unsuccessful
thing * make_thing(thing_type type, void * cookie);

// Get the private data of a thing - returns NULL if it's the wrong type
void * get_thing_data(thing * t, thing_type type);

#endif
