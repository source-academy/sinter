#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>

#include <time.h>
#include <sinter.h>

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

static uint64_t monotonic_ms(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t) ts.tv_sec * 1000u + (uint64_t) ts.tv_nsec / 1000000u;
}

// CLOCK_MONOTONIC counts from boot. The VM turns the value into a float32 once it is large,
// which would make short intervals meaningless on a host that has been up for days, so
// report the time since the runner started instead.
static uint64_t start_ms;

static uint64_t get_time_ms(void) {
  return monotonic_ms() - start_ms;
}

static const char *fault_names[] = {
  "no fault",
  "out of memory",
  "type error",
  "divide by zero",
  "stack overflow",
  "stack underflow",
  "uninitialised load",
  "invalid load",
  "invalid program",
  "internal error",
  "incorrect function arity",
  "program called error()",
  "uninitialised heap"
};

static const char *type_names[] = {
  "unknown",
  "undefined",
  "null",
  "boolean",
  "integer",
  "float",
  "string",
  "array",
  "function"
};

void setup_internals(void);
void display_object_result(sinter_value_t *res, _Bool is_error);

ssize_t check_posix(ssize_t result, const char *msg) {
  if (result == -1 && errno) {
    perror(msg);
    _exit(1);
  }

  return result;
}

static void print_string(const char *s, bool is_error) {
  (void) is_error;
  printf("%s", s);
}

static void print_integer(int32_t v, bool is_error) {
  (void) is_error;
  printf("%d", v);
}

static void print_float(float v, bool is_error) {
  (void) is_error;
  printf("%f", v);
}

static void print_flush(bool is_error) {
  (void) is_error;
  printf("\n");
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    eprintf("Usage: %s <program>\n", argv[0]);
    return 1;
  }

  int program_fd = check_posix(open(argv[1], O_RDONLY), "Failed to open program");
  off_t size;
  {
    struct stat stat_buf;
    check_posix(fstat(program_fd, &stat_buf), "fstat failed");
    size = stat_buf.st_size;
  }
  const unsigned char *program = mmap(NULL, size, PROT_READ, MAP_SHARED, program_fd, 0);
  if (program == MAP_FAILED) {
    check_posix(-1, "mmap failed");
  }

  sinter_printer_float = print_float;
  sinter_printer_string = print_string;
  sinter_printer_integer = print_integer;
  sinter_printer_flush = print_flush;
  start_ms = monotonic_ms();
  sinter_get_time_ms = get_time_ms;

  setup_internals();

  sinter_value_t result = { 0 };
  sinter_fault_t fault = sinter_run(program, size, &result);

  printf("Program exited with fault %s and result type %s: ",
    fault >= (sizeof(fault_names)/sizeof(fault_names[0])) ? "(unknown fault)" : fault_names[fault],
    result.type >= (sizeof(type_names)/sizeof(type_names[0])) ? "(unknown type)" : type_names[result.type]);

  switch (result.type) {
  case sinter_type_undefined:
    printf("undefined");
    break;
  case sinter_type_null:
    printf("null");
    break;
  case sinter_type_boolean:
    printf("%s", result.boolean_value ? "true" : "false");
    break;
  case sinter_type_integer:
    printf("%d", result.integer_value);
    break;
  case sinter_type_float:
    printf("%f", result.float_value);
    break;
  case sinter_type_string:
    printf("%s", result.string_value);
    break;
  case sinter_type_array:
  case sinter_type_function:
    display_object_result(&result, false);
    break;
  default:
    printf("(unable to print value)");
    break;
  }

  printf("\n");

  return 0;
}
