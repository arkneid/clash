SHELL := /bin/bash

# Vars
CC = gcc
CFLAGS = -Wall -Werror -Wextra
RM = rm -rf
NAME = clash
INSTALL_FOLDER = /usr/local

# Source files
SRC_FILES = src/main.c src/builtin.c src/common.c
OBJ_FILES = $(SRC_FILES:.c=.o)

# make options
all: build

$(OBJ_FILES): $(SRC_FILES)

build: $(OBJ_FILES)
	$(CC) $(CFLAGS) $(OBJ_FILES) -o $(NAME)

install: all
	echo "$(INSTALL_FOLDER)/bin/clash" >> /etc/shells
	cp -f $(NAME) $(INSTALL_FOLDER)/bin

uninstall: 
	$(RM) $(INSTALL_FOLDER)/bin/$(NAME)
	sed '/\/usr\/local\/bin\/clash$/d' /etc/shells

clean:
	$(RM) $(OBJ_FILES) $(NAME)

.PHONY: all build install clean uninstall
