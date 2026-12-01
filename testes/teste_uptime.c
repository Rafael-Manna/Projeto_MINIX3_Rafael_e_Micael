#ifndef _NETBSD_SOURCE
#define _NETBSD_SOURCE 1
#endif

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    time_t segundos = get_uptime();

    if (segundos == (time_t)-1) {
        perror("get_uptime");
        return EXIT_FAILURE;
    }

    printf("Tempo de atividade: %" PRIdMAX " segundos\n", (intmax_t)segundos);
    return EXIT_SUCCESS;
}
