#include <stdint.h>
#include <stdlib.h>
#include "svf.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    char *name = NULL;
    size_t name_len = 0;
    if (svf_decode(data, size, &name, &name_len) == SVF_OK)
        free(name);
    return 0;
}
