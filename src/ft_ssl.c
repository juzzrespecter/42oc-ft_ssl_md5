#include "ft_ssl.h"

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
        WR_COMMAND_ERR(cmd);
        return 1;
    }
    opts->mode = mode;
    for (; i < c && args[i][0] == '-'; i++) {
        char *flag = args[i];

        if (ft_strlen(flag) != 2 || !ft_strchr("pqrs", flag[1])) {
            WR_FLAG_ERR(flag);
            return 1;
        }
        switch (flag[1]) {
            case 'p': opts->flags = opts->flags & 1; break;
            case 'q': opts->flags = opts->flags & (1 << 1); break;
            case 'r': opts->flags = opts->flags & (1 << 2); break;
            case 's': opts->flags = opts->flags & (1 << 3); break;
        }
        if (opts->flags | (1 << 3)) {
            i++;
            break;
        }
    }
    opts->args = args[i];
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

static const optfn exec_option[2] = { md5, sha256 };

int main(int argc, char **argv) {
    t_options opts;

    ft_memset(&opts, 0, sizeof(t_options));
    if (argc < 2 || ft_ssl_get_args(argc, argv, &opts)) {
        write(STDERR_FILENO, usage_msg, sizeof(usage_msg));
        exit(EXIT_FAILURE);
    }
    char rd_buffer[32768];
    char output[32];

    // STDIN
    while (read(STDIN_FILENO, rd_buffer, 32768)) {
        exec_option[opts.mode](rd_buffer, output);
    }

    // STR if any

    // FILE

}