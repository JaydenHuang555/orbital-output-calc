
#include "bitdefs.h"
#include "stdio.h"
#include "ioutils.h"

#ifndef EOF
#define EOF -1 /* for linux */
#endif

extern void *malloc(size_t);
extern void free(void*);

extern void *memset(void*, s32, size_t);

#define COMMENT_FLAG '/'
#define CONT '*'
// reads the given stream and returns a malloced buffer containing its contents
s8 *JsonRead(FILE *stream) {
    size_t offset = 0, cap = 32;
    s8 *buff = (s8*)malloc(cap);
    if(!buff) {
        eprintln("unable to allocate memory to heap");
        return 0;
    }
    memset(buff, 0, cap);
    s8 c = 0, putback = 0;
    while((c = getc(stream)) != EOF) {
        if(c == COMMENT_FLAG && putback == COMMENT_FLAG) {
            buff[--offset]  = 0;
            while((c = getc(stream)) != '\n' && c != EOF);
        }
        else if(c == CONT && putback == COMMENT_FLAG) {
            buff[--offset] = 0;
            s8 v = 0;
            while((c = getc(stream))) {
                if(v == CONT && c == COMMENT_FLAG) break;
                if(c == EOF) break;
                v = c;
            }
        }
        buff[offset++] = c;
        if(offset == cap) {
            s8 *next = (s8*)malloc((cap *=  2));
            if(!next) {
                free(buff);
                return 0;
            }
            memset(next, 0, cap);
            for(size_t i = 0; i < offset; i++)
                next[i] = buff[i];
            free(buff);
            buff = next;
        }
    }
    return buff;
}
