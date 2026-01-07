#include "ft_ssl.h"

void debug_params(t_options * opts) {
    switch(opts->mode) {
        case MODE_MD5: write(1, "Mode: MD5\n", sizeof("Mode: MD5\n")); break;
        case MODE_SHA256: write(1, "Mode: SHA256\n", sizeof("Mode: SHA256\n")); break;
        default: break;
    }
    if (opts->flags & (1 << 0)) {
        printf("Hola?? %d\n", opts->flags | (1 << 0));
        write(1, "Flag -p set\n", sizeof("Flag -p set\n"));
    }
    if (opts->flags & (1 << 1)) {
        write(1, "Flag -q set\n", sizeof("Flag -p set\n"));
    }
    if (opts->flags & (1 << 2)) {
        write(1, "Flag -r set\n", sizeof("Flag -p set\n"));        
    }
    if (opts->flags & (1 << 3)) {
        write(1, "Flag -s set\n", sizeof("Flag -p set\n"));        
    }
    write(1, "Arguments:\n", 11);
    for (int i = 0; opts->args[i] && i < 10; i++) {
        printf("    %s\n", opts->args[i]);
    }
    printf("Flag variable: %d\n", opts->flags);

}
static const optfn exec_option[2] = { md5, sha256 };

static int ft_ssl_get_args(int c, char **args, t_options *opts) {
    char *cmd = args[1];
    int mode = MODE_UNKNOWN;
    int i = 2;

    if (!ft_strncmp(cmd, "md5", 4)) {
        mode = MODE_MD5;
    } else if (!ft_strncmp(cmd, "sha256", 7)) {
        mode = MODE_SHA256;
    }
    if (mode == MODE_UNKNOWN) {
        WR_COMMAND_ERR(cmd, ft_strlen(cmd));
        return 1;
    }
    opts->mode = mode;
    for (; i < c && args[i][0] == '-'; i++) {
        char *flag = args[i];

        if (ft_strlen(flag) != 2 || !ft_strchr("pqrs", flag[1])) {
            WR_FLAG_ERR(flag, ft_strlen(flag));
            return 1;
        }
        switch (flag[1]) {
            case 'p': opts->flags = opts->flags | 1; break;
            case 'q': opts->flags = opts->flags | (1 << 1); break;
            case 'r': opts->flags = opts->flags | (1 << 2); break;
            case 's': opts->flags = opts->flags | (1 << 3); break;
        }
        if (opts->flags & (1 << 3)) {
            i++;
            break;
        }
    }
    opts->args = args + i;
    debug_params(opts);
    return 0;
}

static void printsum(int type, const char * digest, uint8_t flags) {
    if (!(flags | (1 << 1))) {

    }
    printf("Placeholder digest: %s, %d\n", digest, type);
    // case stdin w -r
    // case stdin w -p
}

static void digest_stdin(t_options *opts) {
    char     rd_buffer[32768];
    uint32_t output[32] = {
        0x67425301,
        0xEDFCBA45,
        0x98CBADFE,
        0x13DCE476
    };
    int    b = 1;
    size_t len = 0;

    ft_memset(rd_buffer, 0, 32768);
    while (b > 0) {
        b = read(STDIN_FILENO, rd_buffer, 32768);
        if (b < 0) {
            perror("ft_ssl: ");
            break ;
        }
        exec_option[opts->mode](rd_buffer, (char *)output);
        len += (size_t)b;
        ft_memset(rd_buffer, 0, 32768);
    }
    len += (size_t)b;
    printsum(0, (char *)output, opts->flags);
//    int rd_buffer_bla = rd_buffer[b];
//    rd_buffer_bla = rd_buffer_bla & (1 << (b * 8));
//
//    rd_buffer[b] = rd_buffer_bla;

}

static void digest_string(t_options *opts) {
    int fd;

    for (; opts->args; opts->args++) {
        char *file = *opts->args;

        fd = open(file, O_RDONLY);
        if (fd < 0) {
            perror("ft_ssl: ");
            continue ;
        }

    }
}

static void digest_file(t_options *opts) {
    int fd;

    for (; opts->args; opts->args++) {
        char *file = *opts->args;

        fd = open(file, O_RDONLY);
        if (fd < 0) {
            perror("ft_ssl: ");
            continue ;
        }
    }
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
    t_options opts;

    ft_memset(&opts, 0, sizeof(t_options));
    if (argc < 2 || ft_ssl_get_args(argc, argv, &opts)) {
        write(STDERR_FILENO, usage_msg, sizeof(usage_msg));
        exit(EXIT_FAILURE);
    }

    digest_stdin(&opts);
    if (opts.flags & (1 << 3)) {
        digest_string(&opts);
    }
    if (opts.args) {
        digest_file(&opts);
    }
}
