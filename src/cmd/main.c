#include "../internal/helper.h"
#include "../internal/subdir/lib.h"
#include <math.h>
#include <stdio.h>

int main() {
    printf("Hello MoonShell!\n");

    double x = pow(5.0, 2.0);
    printf("x = %f\n", x);

    printf("calling subshit\n");

    print_help();
    print_lib();

    return 0;
}
