CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Ilexer -Isemantic 

TARGET = compiler
OBJ_DIR = obj

SRC_DIRS = . lexer semantic

SRCS = $(shell find lexer semantic -name '*.c') main.c
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

re: clean all

