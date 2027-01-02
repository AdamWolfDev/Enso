typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef float f32;
typedef double f64;

typedef void *Arena;

typedef struct {
    Arena arena;
    Arena arena_diagnostics;
    u8 *source_path;
    u64 source_size;
    u8 *source_data;
} Module;

typedef struct {
    Arena arena;
    u64 module_count;
    Module *modules;
} Program;

Arena ArenaCreate();
void ArenaDelete(Arena arena);
void *ArenaAllocate(Arena arena, u64 size);

void Lex();
void Parse();
void Analyze();

void Generate();
