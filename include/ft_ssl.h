#ifndef _FT_SSL
# define _FT_SSL
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>

# define MODE_MD5 0
# define MODE_SHA256 1
# define MODE_UNKNOWN -1

int ft_strncmp(const char * , const char * , size_t);

# endif //_FT_SSL