# CLAUDE.md

## Build

- `make` to build `jv.so`, `make clean` to remove it
- Requires `libjq-dev` (or equivalent) and `gnumake.h` (from GNU Make source/dev headers)

## Architecture

Single-file GNU Make plugin: `jv.c` → `jv.so` (shared library).

C preprocessor macros (`FUNC_J_J`, `FUNC_J_JJ`, `FUNC_J_JI`, `FUNC_J_JJJ`, `FUNC_B_JJ`) generate wrapper functions that:
1. Parse JSON strings from Make arguments via `jv_parse`
2. Call the underlying libjq `jv_*` function
3. Convert results back to Make-allocated strings via `to_gmk` / `to_gmk_bool`

Functions are registered in `jv_gmk_setup()` via `gmk_add_function`. There is also an unused `__attribute__((constructor))` self-registration registry.

## Usage

Load with `-load jv.so` in a Makefile, then call exposed functions:

```makefile
-load jv.so
o := $(jv_object_set {},"a",123)
```
