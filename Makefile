.PHONY: all clean fclean debug re

SRC := ft_ssl.c \
		md5.c \
		sha.c \
		utils.c

OBJ_DIR := obj/
OBJ     := ${SRC:%.c=${OBJ_DIR}%.o}

vpath %.c src

INC_DIR := include/

MKDIR := mkdir -pv
RM    := rm -rfv

CFLAGS := -Wall -Werror -Wextra
NAME := ft_ssl

all: ${NAME}

${NAME}: ${OBJ}
	${CC} ${CFLAGS} $^ -o $@

${OBJ_DIR}%.o: %.c | ${OBJ_DIR}
	${CC} ${CFLAGS} $< -c -o $@ -I${INC_DIR}

${OBJ_DIR}:
	${MKDIR} $@

clean:
	${RM} ${NAME}

fclean: clean
	${RM} ${OBJ}

re: fclean all

debug:: CFLAGS += -fsanitize=address -g3
debug:: re