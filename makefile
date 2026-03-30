CC     := gcc
CFLAGS := -Wall -Wextra -std=c17 -I./include
NAME   := programa

SRCS := src/main.c src/matriz.c src/ag.c
OBJS := $(SRCS:.c=.o)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(NAME)
	./$(NAME)

clean:
	rm -f $(OBJS) $(NAME)

.PHONY: clean run