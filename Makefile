CC = cc
CFLAGS = -Wall -Wextra -g #-fsanitize=thread #-Werror
LIB = -lc -lpthread
NAME = philo
SRC = $(wildcard src/*.c)
BINDIR = bin
OBJ = $(patsubst src/%.c, $(BINDIR)/%.o, $(SRC))
DEP = $(wildcard *.h)
vpath %.c src

all : $(NAME)

$(BINDIR):
	mkdir -p $(BINDIR)

$(BINDIR)/%.o: %.c $(DEP) | $(BINDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $^ $(LIB) -o $(NAME)

re: fclean all

clean:
	rm -rf $(BINDIR)
fclean: clean
	rm -f $(NAME)

.PHONY:
	all re fclean clean

.SECONDARY:
	$(OBJ)
