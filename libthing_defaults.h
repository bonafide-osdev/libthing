// Default implementations for things

#ifndef libthing_defaults_h
#define libthing_defaults_h

static bool default_buffered(void * a) { (void)a; return false; }
static size_t default_size(void * a) { (void)a; return -1; }
static bool default_seek(void * a, off_t b) { (void)a; (void)b; return false; }
static size_t default_read(void * a, void * b, size_t c) { (void)a; (void)b; (void)c; return 0; }
static size_t default_write(void * a, const void * b, size_t c) { (void)a; (void)b; (void)c; return 0; }
static void default_close(void * a) { (void)a; }
static thing * default_duplicate(void * a) { (void)a; return NULL; }
static bool default_encode(void * a, void ** b, size_t * c, pid_t d)
{ (void)a; (void)b; (void)c; (void)d; return false; }
static void default_finished_encode(void * a, void * b, size_t c) { (void)a; (void)b; (void)c; }
static thing * default_decode(void * a, size_t b) { (void)a; (void)b; return NULL; }

#endif
