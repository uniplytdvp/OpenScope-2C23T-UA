#include "../src/fpga_bitstream.h"
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static void emit(uint8_t value) { putchar(value); }

int main(int argc, char **argv) {
    static uint8_t input[128 * 1024];
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    if (argc != 2) return 2;
    unsigned size = (unsigned)fread(input, 1, sizeof(input), stdin);
    return fpga_stream_image(input, size, (unsigned)strtoul(argv[1], NULL, 10), emit) ? 0 : 1;
}
