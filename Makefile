# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror

# Directories
SRCDIR = src
INCDIR = include

# Subdirectories with C files
SRC_EXE = $(SRCDIR)/execution
SRC_PARC = $(SRCDIR)/parcing

# Source files
SRCS =	main.c error.c\
		$(SRC_EXE)/exec.c \
    	$(SRC_PARC)/parce.c \

# Object files
OBJS = $(SRCS:.c=.o)

# Executable
NAME = cub3d

# Default target
all: ft dirs $(NAME)

# Create directories
dirs:
	mkdir -p $(INCDIR) $(SRCDIR) $(SRC_EXE) $(SRC_PARC)

# minix:
# 	make -C minilibx
ft:
	make -C libft
# Compile executable
#-Lminilibx -lmlx -framework OpenGL -framework AppKit 
$(NAME): $(OBJS) minilibx
	$(CC) $(OBJS) -g3 -Llibft -lft -o $(NAME)

# Compile object files
%.o: %.c
	$(CC) -I $(INCDIR) -c $< -o $@

# Clean object files
clean:
	cd libft && make fclean
	cd minilibx && make clean
	rm -f $(OBJS)

# Clean object files + executable
fclean: clean
	rm -f $(NAME)

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re dirs