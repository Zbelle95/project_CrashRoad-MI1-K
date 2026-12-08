CC = gcc
EXEC = crashroad

# Récupération automatique des dossiers d'en-têtes (Sommaire) et des sources (.c)
INC_DIRS = $(wildcard */Sommaire)
CFLAGS = -Wall -Wextra -g $(addprefix -I, $(INC_DIRS))
LDFLAGS = -lm

SRCS = main.c $(wildcard */Source/*.c)
OBJS = $(SRCS:.c=.o)

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(EXEC)

re: fclean all

.PHONY: all clean fclean re