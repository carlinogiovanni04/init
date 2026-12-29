// INIT Configuration Library
// Copyright (c) 2026 Giovanni Carlino. All rights reserved.
// Licensed under the MIT License.

#include "init.h"

#include <inttypes.h>

int main(void) {
    const char *path = "demo.init";

    InitArena *persist = init_arena_create(INIT_KB(64));
    InitArena *scratch = init_arena_create(INIT_KB(16));
    INIT_ASSERT(persist && scratch);

    InitConfig entries[2] = {
        init_config_create(scratch, "Health",  "100"),
        init_config_create(scratch, "Stamina", "80"),
    };

    InitFile out = init_file_create(persist, entries, INIT_ARRAY_COUNT(entries));
    init_arena_clear(scratch);

    INIT_ASSERT(init_file_write_to_disk(path, &out) == INIT_IO_OK);

    InitIOStatus status = INIT_IO_OK;
    InitFile in = init_file_read_from_disk(path, persist, &status);
    INIT_ASSERT(status == INIT_IO_OK);

    init_header_print(&in.header);

    for (InitU64 i = 0; i < in.header.num_configs; ++i) {
        char *key = init_string_to_cstr_copy(scratch, in.configs[i].key);
        char *val = init_string_to_cstr_copy(scratch, in.configs[i].value);
        printf("%s = %s\n", key, val);
    }

    remove(path);
    init_arena_destroy(scratch);
    init_arena_destroy(persist);
    return 0;
}
