CC = cc
CFLAGS = -Wall -Wextra -Werror
LIB = -lc -lpthread
NAME = philo
SRC = src/actions.c  src/init_data.c  src/philo.c  src/simulation.c  src/utils.c
BINDIR = bin
OBJ = $(patsubst src/%.c, $(BINDIR)/%.o, $(SRC))
DEP = src/philo.h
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
