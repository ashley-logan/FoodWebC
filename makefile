CC = clang
SRCDIR = src
SOURCES = $(addprefix $(SRCDIR)/, main.c web.c print_utils.c helpers.c)
OBJS = $(SOURCES:.c=.o)
TARGET = foodWeb.exe


build:
	rm -f $(OBJS) $(TARGET)
	$(CC) $(SOURCES) -o $(TARGET)

run:
	./$(TARGET)

run_basic:
	./$(TARGET) -b



clean:
	rm -f $(OBJS)
	rm -f $(TARGET)


run_debug:
	./$(TARGET) -d



.PHONY: build run run_basic clean run_debug