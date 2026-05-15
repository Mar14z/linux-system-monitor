CC = gcc
CFLAGS = -Wall -g
TARGET = sysmonitor

all:
	@echo "Building..."
	$(CC) $(CFLAGS) src/main,c -o $(TARGET)
	@echo "Done!"

clean:
	rm -f $(TARGET)