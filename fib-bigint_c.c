#include <bigint_c.h>
#include <stdio.h>

int main(void)
{
    BigIntC a = bigint_from_unsigned_number(0);
    BigIntC b = bigint_from_unsigned_number(1);

    for (size_t i = 0; i < 1000*1000; ++i) {
        //TODO: add inline add!
        BigIntC c = bigint_add_bigint( a, b);
        free_bigint_without_reset(a);
        a = b;
        b = c;
    }
    //NOTE: converting a 200k long number to string is really slow in my lib atm, worse than python and gmp (obviously, as they use optimized algorithms) and also worse then the implementation from tsoding, as he doesn't use the full bits, but just a base 10 digit per uint64_t, which makes printing and addition faster, but using more memory with large numbers

    //TODO: make the string printing faster and use it
    // char * const str = bigint_to_string(a); 
    // printf("%s\n", str);
    // free(str);

    free_bigint(&a);
    free_bigint(&b);
    return 0;
}
