// The main thing operations

#include "thing/libthing.h"
#include "thing/libthing_backend.h"
#include "libthing_defaults.h" // Default thing operations
#include "os.h"
#include "types.h"
#include "assert.h"
#include "stdio.h"
#include "malloc.h"

// The set of thing operations
static struct thing_operations * thing_ops[thing_end];

// The thing type
struct _thing {
	thing_type type;
	void * cookie;
};

//
// Thing server operations
//

void register_thing_type(thing_type type, struct thing_operations * ops) {
	// Check it's not registered already and is valid
	assert(type >= 0 && type < thing_end && thing_ops[type] == NULL);
	assert(ops);
	
	// Fill in the operations with defaults if they're not implemented
	#define replace(op) if (!ops->op) ops->op = default_##op;
	replace(buffered);
	replace(size);
	replace(seek);
	replace(read);
	replace(write);
	replace(close);
	replace(duplicate);
	replace(encode);
	replace(finished_encode);
	replace(decode);
	#undef replace
	
	// Now register it
	thing_ops[type] = ops;
}

thing * make_thing(thing_type type, void * cookie) {
	thing * result = malloc(sizeof(thing));
	if (!result) return NULL;
		
	result->type = type;
	result->cookie = cookie;
	
	return result;
}

void * get_thing_data(thing * t, thing_type type) {
	assert(t);
	
	if (t->type != type) return NULL;
	else return t->cookie;
}

//
// Front-end operations
//

// Most of these just call the back-end operations
// A generic thing calling macro
#define call(op, ...) \
	({ assert(t); \
	thing_ops[t->type]->op(t->cookie, ##__VA_ARGS__); })

bool thing_buffered(thing * t) {
	return call(buffered);
}

size_t thing_size(thing * t) {
	return call(size);
}

bool thing_seek(thing * t, off_t pos) {
	return call(seek, pos);
}

size_t thing_read(thing * t, void * buffer, size_t size) {
	return call(read, buffer, size);
}

size_t thing_write(thing * t, const void * buffer, size_t size) {
	return call(write, buffer, size);
}

void thing_close(thing * t) {
	call(close);
	free(t);
}

thing * thing_duplicate(thing * t) {
	return call(duplicate);
}

bool thing_send(thing * t, pid_t receiver) {
	// Get the encoded data from the back end
	void * data = NULL;
	size_t size = 0;
	
	bool result = call(encode, &data, &size, receiver);
	// (reply_ipc sends without waiting for an answer: the receiver only receives)
	struct ipc_mesg ipc_out = { .to = receiver, .message = -1 };
	
	if (!result) {
		// Send a failed message
		reply_ipc(&ipc_out);
		call(finished_encode, data, size);
		return false;
	}
		
	// Now send the IPC
	// First the size of data
	ipc_out.message = size;
	reply_ipc(&ipc_out);
	
	// Now the data itself
	ipc_out.message = t->type;
	ipc_out.copy_data = data;
	ipc_out.copy_length = size;
	reply_ipc(&ipc_out);
	call(finished_encode, data, size);
	return true;
}

thing * thing_receive(pid_t sender) {
	u32 code;
	u32 size;
	void * data;

	// Get the size from IPC	
	struct ipc_mesg ipc_in = { .to = sender };
	receive_ipc(&ipc_in);
	size = ipc_in.message;
	
	if (size == (u32)-1)
		return NULL; // Sending failed
	
	// Try to prevent people clogging up our address space
	if (size > 0x10000) {
		printf("libthing: Received a thing of size 0x%x, which was too big\n",
			(unsigned int)size);
		// Take in the other IPC as well
		receive_ipc(&ipc_in);
		return NULL;
	}
	
	// Now allocate room for the data
	data = (void *)malloc(size);
	
	if (!data) {
		receive_ipc(&ipc_in);
		return NULL;
	}
	
	// Now read in the data
	ipc_in.copy_data = data;
	ipc_in.copy_length = size;
	receive_ipc(&ipc_in);
	code = ipc_in.message;
	
	// Make sure the thing type is valid
	if (code >= thing_end || thing_ops[code] == NULL) {
		free(data);
		return NULL;
	}
	
	// Now get the right thing to reassemble a thing for us
	thing * result = thing_ops[code]->decode(data, size);
	
	// And finish off
	free(data);
	return result;
}
