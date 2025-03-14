/*
 * Something
 *
 */

#include <glob.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <gnumake.h>
#include <jv.h>

int plugin_is_GPL_compatible;

const char *get_kind(jv val) { return jv_kind_name(jv_get_kind(val)); }

static jv parse_arg(const char *fn, int idx, const char *raw) {
  jv val = jv_parse(raw);
  if (!jv_is_valid(val)) {
    fprintf(stderr, "%s: failed to parse argument %d: %s\n", fn, idx, raw);
    jv_free(val);
    return jv_null();
  }
  return val;
}

char *to_gmk(jv val) {
  jv str = jv_dump_string(val, 0);

  const char *buf = jv_string_value(str);
  size_t len = strlen(buf);
  char *out = gmk_alloc(len + 1);
  strncpy(out, buf, len);
  out[len] = 0;

  jv_free(str);

  return out;
}

char *to_gmk_bool(int b) {
  char *buf = gmk_alloc(2);
  buf[0] = b == 0 ? '0' : '1';
  buf[1] = 0;
  return buf;
};

char *to_gmk_int(int n) {
  char tmp[32];
  int len = snprintf(tmp, sizeof(tmp), "%d", n);
  char *out = gmk_alloc(len + 1);
  memcpy(out, tmp, len + 1);
  return out;
}

typedef struct {
  const char *name;
  gmk_func_ptr f;
  int min_args;
  int max_args;
  int flags;
} JsonFuncEntry;

static JsonFuncEntry json_func_registry[100]; // Adjust size as needed
static int json_func_count = 0;

#define FUNC_J_J(name)                                                         \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    jv res = name(arg0);                                                       \
    return to_gmk(res);                                                        \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 1, 1, 0};                              \
  }

#define FUNC_B_JJ(name)                                                        \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    jv arg1 = parse_arg(#name, 1, argv[1]);                                    \
    int res = name(arg0, arg1);                                                \
    return to_gmk_bool(res);                                                   \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 2, 2, 0};                              \
  }

#define FUNC_J_JJ(name)                                                        \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    jv arg1 = parse_arg(#name, 1, argv[1]);                                    \
    jv res = name(arg0, arg1);                                                 \
    return to_gmk(res);                                                        \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 2, 2, 0};                              \
  }

#define FUNC_J_JI(name)                                                        \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    int arg1 = atoi(argv[1]);                                                  \
    jv res = name(arg0, arg1);                                                 \
    return to_gmk(res);                                                        \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 2, 2, 0};                              \
  }

#define FUNC_J_JJJ(name)                                                       \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    jv arg1 = parse_arg(#name, 1, argv[1]);                                    \
    jv arg2 = parse_arg(#name, 2, argv[2]);                                    \
    jv res = name(arg0, arg1, arg2);                                           \
    return to_gmk(res);                                                        \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 3, 3, 0};                              \
  }

#define FUNC_J_0(name)                                                         \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv res = name();                                                           \
    return to_gmk(res);                                                        \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 0, 1, 0};                              \
  }

#define FUNC_I_J(name)                                                         \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    int res = name(arg0);                                                      \
    return to_gmk_int(res);                                                    \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 1, 1, 0};                              \
  }

#define FUNC_J_JIJ(name)                                                       \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    int arg1 = atoi(argv[1]);                                                  \
    jv arg2 = parse_arg(#name, 2, argv[2]);                                    \
    jv res = name(arg0, arg1, arg2);                                           \
    return to_gmk(res);                                                        \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 3, 3, 0};                              \
  }

#define FUNC_J_JII(name)                                                       \
  char *_##name(const char *nm, unsigned int argc, char **argv) {              \
    jv arg0 = parse_arg(#name, 0, argv[0]);                                    \
    int arg1 = atoi(argv[1]);                                                  \
    int arg2 = atoi(argv[2]);                                                  \
    jv res = name(arg0, arg1, arg2);                                           \
    return to_gmk(res);                                                        \
  }                                                                            \
  __attribute__((constructor)) static void register_##name() {                 \
    json_func_registry[json_func_count++] =                                    \
        (JsonFuncEntry){#name, _##name, 3, 3, 0};                              \
  }

/*
 * Array functions
 */

FUNC_J_JI(jv_array_get);
FUNC_I_J(jv_array_length);
FUNC_J_JIJ(jv_array_set);
FUNC_J_JJ(jv_array_append);
FUNC_J_JJ(jv_array_concat);
FUNC_J_JII(jv_array_slice);

/*
 * Object functions
 */

FUNC_J_JJ(jv_object_get);
FUNC_B_JJ(jv_object_has);
FUNC_J_JJJ(jv_object_set);
FUNC_J_JJ(jv_object_delete);
FUNC_J_JJ(jv_object_merge);
FUNC_J_JJ(jv_object_merge_recursive);
FUNC_I_J(jv_object_length);

/*
 * Constructors
 */

FUNC_J_0(jv_null);
FUNC_J_0(jv_true);
FUNC_J_0(jv_false);
FUNC_J_0(jv_array);
FUNC_J_0(jv_object);

char *_jv_number(const char *nm, unsigned int argc, char **argv) {
  double d = strtod(argv[0], NULL);
  jv res = jv_number(d);
  return to_gmk(res);
}
__attribute__((constructor)) static void register_jv_number() {
  json_func_registry[json_func_count++] =
      (JsonFuncEntry){"jv_number", _jv_number, 1, 1, 0};
}

char *_jv_string(const char *nm, unsigned int argc, char **argv) {
  jv res = jv_string(argv[0]);
  return to_gmk(res);
}
__attribute__((constructor)) static void register_jv_string() {
  json_func_registry[json_func_count++] =
      (JsonFuncEntry){"jv_string", _jv_string, 1, 1, 0};
}

char *_jv_type(const char *nm, unsigned int argc, char **argv) {
  jv arg0 = parse_arg("jv_type", 0, argv[0]);
  const char *kind = jv_kind_name(jv_get_kind(arg0));
  size_t len = strlen(kind);
  char *out = gmk_alloc(len + 1);
  memcpy(out, kind, len + 1);
  jv_free(arg0);
  return out;
}
__attribute__((constructor)) static void register_jv_type() {
  json_func_registry[json_func_count++] =
      (JsonFuncEntry){"jv_type", _jv_type, 1, 1, 0};
}

/*
 * Equality
 */

FUNC_B_JJ(jv_equal);
FUNC_B_JJ(jv_identical);

/*
 * Utility functions
 */

FUNC_B_JJ(jv_contains);
FUNC_J_JJ(jv_get);
FUNC_J_JJ(jv_getpath);
FUNC_J_JJ(jv_has);
FUNC_J_JJ(jv_delpaths);
FUNC_J_J(jv_keys);
FUNC_J_J(jv_keys_unsorted);
FUNC_J_JJJ(jv_set);
FUNC_J_JJJ(jv_setpath);
FUNC_J_JJ(jv_sort);
FUNC_J_JJ(jv_group);
FUNC_J_JJ(jv_unique);

/*
 * String functions
 */

FUNC_J_JII(jv_string_slice);

/*
 * Setup
 */

int jv_gmk_setup(const gmk_floc *floc) {
  for (int i = 0; i < json_func_count; i++) {
    JsonFuncEntry *e = &json_func_registry[i];
    gmk_add_function(e->name, e->f, e->min_args, e->max_args, e->flags);
  }
  return 1;
}
