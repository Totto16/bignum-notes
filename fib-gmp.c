#include <gmp.h>

int main(void)
{
    mpz_t a = {0};
    mpz_t b = {0};
    mpz_t c = {0};
    mpz_set_ui(a, 0);
    mpz_set_ui(b, 1);
    for (size_t i = 0; i < 1000*1000; ++i) {
        mpz_add(c, a, b);
        mpz_set(a, b);
        mpz_set(b, c);
    }
    gmp_printf("%Zd\n", a);
    
    mpz_clear(a);
    mpz_clear(b);
    mpz_clear(c);
    return 0;
}
