# INIT

Single-header, handmade C99 library for reading and writing binary key-value config files.

## Quick Example

```c
#include "init.h"

int main(void) {
    InitArena *persist = init_arena_create(INIT_KB(64));
    InitArena *scratch = init_arena_create(INIT_KB(16));

    InitConfig entries[2] = {
        init_config_create(scratch, "Health",  "100"),
        init_config_create(scratch, "Stamina", "80"),
    };

    InitFile out = init_file_create(persist, entries, INIT_ARRAY_COUNT(entries));
    init_arena_clear(scratch);
    init_file_write_to_disk("demo.init", &out);

    InitIOStatus status = INIT_IO_OK;
    InitFile in = init_file_read_from_disk("demo.init", persist, &status);

    init_arena_destroy(scratch);
    init_arena_destroy(persist);
    return status == INIT_IO_OK ? 0 : 1;
}
```

## Build & Test


Linux:

```sh
make
./bin/example

```

Windows:
```sh
.\build.bat
.\bin\example

```

## AI Usage Policy

All code in this repository is written and maintained by humans. AI tools are not used to generate code for this project.

## License

Copyright (c) 2026 Giovanni Carlino

Licensed under the MIT License. See [LICENSE](https://www.github.com/carlinogiovanni04/init/LICENSE) for details.


