NAME= so_long

SRCDIR = src
OBJDIR = obj
INCDIR = include
INCLIB=$(INC)/../lib

LIBFTDIR = $(SRCDIR)/libft/
GNLDIR = $(SRCDIR)/get_next_line/
PRINTF_DIR = $(SRCDIR)/ft_printf/

SRC = ./src/main.c ./src/is_map_ok.c ./src/free_all.c ./src/find_path.c
OBJ = $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

CC = gcc
CFLAGS= -Wall -Wextra -Werror -I$(INC) -O3 -I.. -g
LFLAGS = -L.. -lmlx -L$(INCLIB) -lXext -lX11 -lm
ifeq ($(UNAME), Darwin)
	# mac
	CC = clang
else ifeq ($(UNAME), FreeBSD)
	# FreeBSD
	CC = clang
else
	#Linux and others...
	CC	= gcc
	LFLAGS += -lbsd
endif

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) -Llib -lft $(LFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
