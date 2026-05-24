#ifndef TYPES_H_
#define TYPES_H_

/* Unsigned */
typedef unsigned char       u8;
typedef unsigned short      u16;
typedef unsigned int        u32;
typedef unsigned long long  u64;

/* Signed */
typedef signed char         i8;
typedef signed short        i16;
typedef signed int          i32;
typedef signed long long    i64;

/* Pointer-sized types — change based on your architecture */
#if defined(__x86_64__)
    typedef u64     uptr;
    typedef i64     iptr;
    typedef u64     usize;
    typedef i64     isize;
#elif defined(__i386__)
    typedef u32     uptr;
    typedef i32     iptr;
    typedef u32     usize;
    typedef i32     isize;
#endif

/* Limits */
#define U8_MAX   0xFF
#define U16_MAX  0xFFFF
#define U32_MAX  0xFFFFFFFF
#define U64_MAX  0xFFFFFFFFFFFFFFFFULL

#define I8_MIN    (-128)
#define I8_MAX    127
#define I16_MIN   (-32768)
#define I16_MAX   32767
#define I32_MIN   (-2147483648)
#define I32_MAX   2147483647
#define I64_MIN   (-9223372036854775808LL)
#define I64_MAX   9223372036854775807LL

/* Null */
#define NULL ((void*)0)

/* Boolean */
typedef u8 bool;
#define true  1
#define false 0

#endif