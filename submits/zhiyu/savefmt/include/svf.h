#ifndef SVF_H
#define SVF_H

#include<stddef.h>
#include<stdint.h>

#define SVF_OK           0
#define SVF_ERR_MAGIC    1
#define SVF_ERR_VER      2
#define SVF_ERR_TRUNC    3

int svf_decode(const uint8_t *data, size_t size, char **name, size_t *name_len);

#endif
