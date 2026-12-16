#include <stdio.h>
#include <string.h>

#include "zbtc/version.h"

/* Called from test_bytes.c, which owns the target's single main(). */
int test_version(void)
{
    if (ZBTC_VERSION_MAJOR != 0 ||
        ZBTC_VERSION_MINOR != 1 ||
        ZBTC_VERSION_PATCH != 0) {
        (void)fprintf(stderr, "Unexpected ZBTC Core numeric version.\n");
        return 1;
    }

    if (strcmp(ZBTC_VERSION_STRING, "0.1.0-dev") != 0) {
        (void)fprintf(stderr, "Unexpected ZBTC Core version string.\n");
        return 1;
    }

    (void)printf("ZBTC Core version test passed.\n");
    return 0;
}
