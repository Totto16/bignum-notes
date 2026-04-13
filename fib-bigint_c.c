#include <bigint_c.h>
#include <stdio.h>

int main(void)
{
    BigIntC a = bigint_from_unsigned_number(0);
    BigIntC b = bigint_from_unsigned_number(1);
    BigIntC c = {0};

    for (size_t i = 0; i < 1000*1000; ++i) {
        c = bigint_add_bigint( a, b);
        a = b;
        b =c;
    }
    printf("%s\n", bigint_to_string(a));
    return 0;
}
