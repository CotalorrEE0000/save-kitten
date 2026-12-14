#include "svf.h"
#include<string.h>
#include<stdlib.h>

int svf_decode(const uint8_t *data, size_t size, char **name, size_t *name_len)
{
    if(name) *name = NULL;
    if(name_len) *name_len = 0;

    if(size < 12) return SVF_ERR_TRUNC;
    if(data[0] != 0x5A || data[1] != 0x59 || data[2] != 0x55)
        return SVF_ERR_MAGIC;
    if(data[3] != 1) return SVF_ERR_VER;

    uint16_t len = (uint16_t)data[10] | ((uint16_t)data[11] << 8);
    #ifdef ALLOC_FIRST
        char *buf = malloc(len ? len : 1);
        if(!buf) return SVF_ERR_TRUNC;
        if(len > 0) memcpy(buf, data + 12, len);
        if(size - 12 < len)
        {
            free(buf);
            return SVF_ERR_TRUNC;
        }

    #else
        if(size - 12 < len) return SVF_ERR_TRUNC;
        char *buf = malloc(len ? len : 1);
        if(!buf) return SVF_ERR_TRUNC;
        if(len > 0) memcpy(buf, data + 12, len);
    #endif
    if (name) {
        *name = buf;
    } else {
        free(buf); 
    }
    if(name_len) *name_len = len;
    return SVF_OK;
}
