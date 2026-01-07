#ifndef _FT_SSL
# define _FT_SSL
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdint.h>
# include <fcntl.h>

# define MODE_MD5 0
# define MODE_SHA256 1
# define MODE_UNKNOWN -1

# define WR_COMMAND_ERR(x) {\
    write(STDERR_FILENO, "ft_ssl: ", 8);\
    write(STDERR_FILENO, x, sizeof(x));\
    write(STDERR_FILENO, ": unknown command\n", 18);\
}

# define WR_FLAG_ERR(x) {\
    write(STDERR_FILENO, "ft_ssl: ", 8);\
    write(STDERR_FILENO, x, sizeof(x));\
    write(STDERR_FILENO, ": invalid flag\n", 15);\
}

typedef struct s_options {
    int mode;
    char ** args;
    uint8_t flags;
} t_options;

typedef void (*optfn)(char *, char * );

int ft_strncmp(const char * , const char * , size_t);
char * ft_strchr(const char *, char);
size_t ft_strlen(const char *);
void ft_memset(void *, char, size_t);

void md5(char *, char *);
void sha256(char *, char *);

# endif //_FT_SSL