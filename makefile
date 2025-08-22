CC = gcc
CFLAGS = -Wall -g
TARGET = shell
SRCS = shell.c cd.c display.c history.c echo.c pwd.c
OBJS = $(SRCS:.c=.o)
DEPS = cd.h display.h history.h echo.h pwd.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)