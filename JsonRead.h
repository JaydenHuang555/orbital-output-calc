#ifndef JSONREAD_H
#define JSONREAD_H

#include "bitdefs.h"
#include "stdio.h"

#ifdef __linux__
#define EOL '\n'
#else
#warning "please compile on linux with gcc"
#endif

extern s8 *JsonRead(FILE *targetJSON); 

#endif
