NAME    = push_swap
CC      = cc
CFLAGS  = -Wall -Wextra -Werror

SRCS    = main.c ft_memset.c index_utils.c adaptive_sort.c \
          assign_index.c benchmark.c benchmark_utils.c complex_sort.c \
          disorder.c free_stack.c ft_split.c medium_sort.c \
          parse_flag.c parse_number.c parse_utils.c push.c \
          reverse_rotate.c rotate.c simple_sort.c swap.c \
          utils.c stack_build.c

OBJS    = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re