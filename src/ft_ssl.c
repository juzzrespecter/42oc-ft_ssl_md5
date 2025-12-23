#include "ft_ssl.h"

static int ft_ssl_get_args(int c, char **args) {
    char *cmd = args[1];
    int mode = MODE_UNKNOWN;

    if (!ft_strncmp(cmd, "md5", 4)) {
        mode = MODE_MD5;
    } else if (!ft_strncmp(cmd, "sha256", 7)) {
        mode = MODE_SHA256;
    }
    if (mode == MODE_UNKNOWN) {
//        write(STDERR_FILENO, )
    }
    for (int i = 0; i < c; i++) {

    }
    return 0;
}

static const char usage_msg[] = 
"usage: ./ft_ssl COMMAND [FLAGS] [FILE|STRING]\n"
"\n"
"available commands:\n"
"  md5\n"
"  sha256\n"
"\n"
"flags:\n"
"  -p    echo STDIN to STDOUT and append the checksum to STDOUT\n"
"  -q    quiet output\n"
"  -r    reverse format of the output\n"
"  -s    print the sum of the given string\n";


int main(int argc, char **argv) {
    if (argc < 2 || ft_ssl_get_args(argc, argv)) {
        write(STDERR_FILENO, usage_msg, sizeof(usage_msg));
        exit(EXIT_FAILURE);
    }

}