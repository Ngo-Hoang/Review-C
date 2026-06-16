#include <stdio.h>
#include <limits.h>
#include <float.h>

/* Compute unsigned max */
unsigned long long unsigned_max(int bits)
{
    return (1ULL << bits) - 1;
}

/* Compute signed max */
long long signed_max(int bits)
{
    return (1LL << (bits - 1)) - 1;
}

/* Compute signed min */
long long signed_min(int bits)
{
    return -(1LL << (bits - 1));
}

int main()
{
    printf("===== VALUES FROM STANDARD HEADERS =====\n\n");

    printf("char:\n");
    printf("  CHAR_MIN = %d\n", CHAR_MIN);
    printf("  CHAR_MAX = %d\n", CHAR_MAX);
    printf("  UCHAR_MAX = %u\n\n", UCHAR_MAX);

    printf("short:\n");
    printf("  SHRT_MIN = %d\n", SHRT_MIN);
    printf("  SHRT_MAX = %d\n", SHRT_MAX);
    printf("  USHRT_MAX = %u\n\n", USHRT_MAX);

    printf("int:\n");
    printf("  INT_MIN = %d\n", INT_MIN);
    printf("  INT_MAX = %d\n", INT_MAX);
    printf("  UINT_MAX = %u\n\n", UINT_MAX);

    printf("long:\n");
    printf("  LONG_MIN = %ld\n", LONG_MIN);
    printf("  LONG_MAX = %ld\n", LONG_MAX);
    printf("  ULONG_MAX = %lu\n\n", ULONG_MAX);

    printf("===== DIRECT COMPUTATION =====\n\n");

    int char_bits  = sizeof(char)  * 8;
    int short_bits = sizeof(short) * 8;
    int int_bits   = sizeof(int)   * 8;
    int long_bits  = sizeof(long)  * 8;

    printf("char (%d bits):\n", char_bits);
    printf("  signed min = %lld\n", signed_min(char_bits));
    printf("  signed max = %lld\n", signed_max(char_bits));
    printf("  unsigned max = %llu\n\n", unsigned_max(char_bits));

    printf("short (%d bits):\n", short_bits);
    printf("  signed min = %lld\n", signed_min(short_bits));
    printf("  signed max = %lld\n", signed_max(short_bits));
    printf("  unsigned max = %llu\n\n", unsigned_max(short_bits));

    printf("int (%d bits):\n", int_bits);
    printf("  signed min = %lld\n", signed_min(int_bits));
    printf("  signed max = %lld\n", signed_max(int_bits));
    printf("  unsigned max = %llu\n\n", unsigned_max(int_bits));

    printf("long (%d bits):\n", long_bits);
    printf("  signed min = %lld\n", signed_min(long_bits));
    printf("  signed max = %lld\n", signed_max(long_bits));
    printf("  unsigned max = %llu\n\n", unsigned_max(long_bits));

    printf("===== FLOATING-POINT RANGES =====\n\n");

    printf("float:\n");
    printf("  min = %e\n", FLT_MIN);
    printf("  max = %e\n\n", FLT_MAX);

    printf("double:\n");
    printf("  min = %e\n", DBL_MIN);
    printf("  max = %e\n\n", DBL_MAX);

    printf("long double:\n");
    printf("  min = %Le\n", LDBL_MIN);
    printf("  max = %Le\n\n", LDBL_MAX);

    return 0;
}
