CC       ?= gcc
SDL_CF   := $(shell sdl2-config --cflags)
SDL_LIBS := $(shell sdl2-config --libs)
CFLAGS   ?= -std=c11 -Wall -Wextra -O2 $(SDL_CF)
LDLIBS   := $(SDL_LIBS) -lm

TARGET   := jeu_petits_chevaux
SRCS     := grille.c logique.c plateau.c amani.c click.c
OBJS     := $(SRCS:.c=.o)
HDRS     := logique.h plateau.h amani.h click.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)
