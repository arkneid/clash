SHELL := /bin/bash

# Vars
CC = gcc

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
    LDLIBS = -ldl 
endif

CFLAGS = -Wall -Werror -Wextra -DVERSION=\"v1.0\"
LDFLAGS = -rdynamic
RM = rm -rf
NAME = clash
INSTALL_FOLDER = /usr/local

# Source files
SRC_FILES = src/main.c src/builtin.c src/common.c src/handle_plugins.c
OBJ_FILES = $(SRC_FILES:.c=.o)

# make options
all: build

$(OBJ_FILES): $(SRC_FILES)

build: $(OBJ_FILES)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJ_FILES) -o $(NAME) $(LDLIBS)

install: all
	sed -i '/\/usr\/local\/bin\/clash/d' /etc/shells
	echo "$(INSTALL_FOLDER)/bin/clash" >> /etc/shells
	cp -f $(NAME) $(INSTALL_FOLDER)/bin
	$(SHELL) install_plugins.sh
	mkdir -p /opt/clash/plugins
	cp -fp ./plugins/*.so /opt/clash/plugins
	chmod 755 /opt/clash/plugins -R

uninstall: 
	$(RM) $(INSTALL_FOLDER)/bin/$(NAME)
	sed -i '/\/usr\/local\/bin\/clash/d' /etc/shells
	$(RM) /opt/clash

clean:
	$(RM) $(OBJ_FILES) $(NAME)
	$(RM) ./plugins/*.so

.PHONY: all build install clean uninstall
