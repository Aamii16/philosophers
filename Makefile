CC = cc
FLAGS = -Wall -Wextra -g #-Werror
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

$(BINDIR)/%.o: %.c | $(BINDIR) | $(DEP)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ) 
	$(CC) $^ $(LIB) -o $(NAME)

re: fclean all

clean:
	rm -rf $(BINDIR) $(NAME)
fclean: clean
	rm -f $(NAME)

.PHONY:
	all re fclean clean

.SECONDARY:
	$(OBJ)
