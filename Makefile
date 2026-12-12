NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

SRCS = main.c \
	parsing/flags.c \
	parsing/parse_args.c \
	parsing/parse_stack.c \
	parsing/parse_bench.c \
	utils/compute_disorder.c \
	utils/utils_base.c \
	utils/utils_revers.c \
	utils/utils_rotate.c \
	utils/utils_sp.c \
	utils/utils_stack.c \
	utils/free_split.c \
	algorithms/adaptive_sort.c \
	algorithms/radix_sort.c \
	algorithms/simple_sort.c \
	algorithms/small_sort.c \
	algorithms/medium_sort/index.c \
	algorithms/medium_sort/medium_sort.c \
	algorithms/medium_sort/push_all_chunks.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	make -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I. -I$(LIBFT_DIR) -c $< -o $@

clean:
	rm -f $(OBJS)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
