NAME = tester

CC = cc
CFLAGS = -Wall -Wextra -Werror
INCLUDES = -I.

SOURCES = main.c \
          ft_tester.c \
		  ft_parse_tester_format.c \
          utils/ft_putbuffer_fd.c \
		  utils/ft_isflag.c \
		  utils/ft_isspecifier.c \
		  utils/ft_putptr_fd.c \
		  utils/ft_putu64_fd.c \
		  utils/ft_putbase_u64_fd.c \
		  utils/ft_isdigit.c \
		  utils/ft_putstr_fd.c \
		  utils/ft_putendl_fd.c \
		  utils/ft_putnbr_fd.c \
		  utils/ft_strlen.c \
		  utils/ft_strncmp.c \
		  utils/ft_memcmp.c \
          tests/ft_test_c.c \
          tests/ft_test_s.c \
          tests/ft_test_p.c \
          tests/ft_test_d.c \
          tests/ft_test_i.c \
          tests/ft_test_u.c \
          tests/ft_test_x.c \
          tests/ft_test_X.c \
          tests/ft_test_f.c \
          tests/ft_test_percent.c

OBJECTS = $(SOURCES:.c=.o)

PRINTF_DIR = ..
PRINTF = $(PRINTF_DIR)/libftprintf.a

all: $(NAME)

$(NAME): $(OBJECTS)
	make -C $(PRINTF_DIR)
	$(CC) $(CFLAGS) $(OBJECTS) $(PRINTF) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

a: $(NAME)
	./$(NAME)

c: $(NAME)
	./$(NAME) c

s: $(NAME)
	./$(NAME) s

p: $(NAME)
	./$(NAME) p

d: $(NAME)
	./$(NAME) d

i: $(NAME)
	./$(NAME) i

u: $(NAME)
	./$(NAME) u

x: $(NAME)
	./$(NAME) x

X: $(NAME)
	./$(NAME) X

f: $(NAME)
	./$(NAME) f

percent: $(NAME)
	./$(NAME) %

clean:
	rm -f $(OBJECTS)
	make clean -C $(PRINTF_DIR)

fclean: clean
	rm -f $(NAME)
	make fclean -C $(PRINTF_DIR)
	rm -f SUCCED_LOG.txt
	rm -f FAILED_LOG.txt

re: fclean all

.PHONY: all a c s p d i u x X f percent clean fclean re
