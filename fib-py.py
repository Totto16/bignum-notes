import sys
sys.set_int_max_str_digits(500_000);

a = 0
b = 1
for i in range(1000_000):
    c = a + b
    a = b
    b = c
print(a)
