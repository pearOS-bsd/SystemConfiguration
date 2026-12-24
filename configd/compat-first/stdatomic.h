/* The header tree's <stdatomic.h> (xnu's copy of clang's) is empty when the compiler's own includes it first: take the compiler's definitions. */
#undef __STDC_HOSTED__
#define __STDC_HOSTED__ 0
#include_next <stdatomic.h>
#undef __STDC_HOSTED__
#define __STDC_HOSTED__ 1
