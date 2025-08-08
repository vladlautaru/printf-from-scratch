#include "my_printf.h"

#include <io.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int original_count, from_scratch_count;

    int i = 643643;
    original_count = printf("Original: %d\n", i);
    from_scratch_count = my_printf("From scratch: %d\n", i);

    my_printf("Original count: %d\n", original_count);
    my_printf("From scratch count: %d (original + 4)\n", from_scratch_count);
    
    return 0;
}