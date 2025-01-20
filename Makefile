NAME = so_long
# Répertoires
SRCDIR = src
OBJDIR = obj
INCDIR = include

# Sous-dossiers
CHECKERDIR = $(SRCDIR)/map_checker/
UTILSDIR = $(SRCDIR)/utils/
GRAPHICSDIR = $(SRCDIR)/graphics/

# Sources et objets
CHECKER_SRC = $(CHECKERDIR)find_path.c $(CHECKERDIR)is_map_ok.c\
			  $(CHECKERDIR)map_utils1.c $(CHECKERDIR)map_utils2.c
UTILS_SRC = $(UTILSDIR)free_all.c
GRAPHICS_SRC = $(GRAPHICSDIR)set_display.c $(GRAPHICSDIR)handle_key.c

SRC = $(SRCDIR)/main.c $(CHECKER_SRC) $(UTILS_SRC) $(GRAPHICS_SRC)
OBJ = $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Options de compilation
CC = cc
CFLAGS = -Wall -Wextra -Werror
LFLAGS = -L/usr/local/lib -lmlx -lXext -lX11 -lm

UNAME := $(shell uname)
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

# Règles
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
