# include "ft_ssl.h"

int ft_strncmp(const char * s1, const char * s2, size_t n) {
    size_t i = 0;

    while (s1[i] && s2[i] && s1[i] == s2[i] && i < n) {
        i++;
    }
    return s1[i] - s2[i];
}

char * ft_strchr(const char * s, int c) {
    while (*s && *s != c) { s++; }
    if (!*s) {
        return NULL;
    }
    return (char *)s;
}

size_t ft_strlen(const char * s) {
    size_t c = 0;
    while (s[c]) { c++; }
    return c;
}


void ft_memset(void *s, char c, size_t n) {
    size_t i = 0;
    while (i < n) {
        ((char *)s)[i++] = c;
    }
}