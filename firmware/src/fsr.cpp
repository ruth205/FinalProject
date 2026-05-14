#include "fsr.h"
#include <stdio.h>

static void fsr_begin() { printf("FSR: init (stub)\n"); }
static int fsr_read(int idx) { return 0; }

static FSRReader reader = {fsr_begin, fsr_read};

FSRReader *fsr_get_reader() { return &reader; }
#include "../include/fsr.h"

namespace firmware { namespace fsr {

void init() {}
int read_channel(int ch) { (void)ch; return 0; }

}} // namespace
