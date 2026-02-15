# Mihenk Benchmark Makefile for x86

PLATFORM      = Linux
CPU_NAME      = Generic x86
CPU_CLOCK_HZ  = 3200000000UL  # 3.2 GHz
COMPILER      = GCC

# Base flags
BASE_CFLAGS   = -O3 -Wall -Wextra -Icore -Iport

# We use MH_ prefix to verify we are using our custom macros
DEFINES = -DMH_PLATFORM="\"$(PLATFORM)\"" \
          -DMH_CPU_NAME="\"$(CPU_NAME)\"" \
          -DMH_CPU_CLOCK_HZ=$(CPU_CLOCK_HZ) \
          -DMH_COMPILER="\"$(COMPILER)\"" \
          -DMH_FLAGS="\"$(BASE_CFLAGS)\""

CFLAGS = $(BASE_CFLAGS) $(DEFINES)

LDFLAGS = 

# Source files
SRCS = main.c \
       core/mh_main.c \
       core/mh_tests.c \
       core/mh_lib.c \
       port/mh_port.c

# Object files
OBJS = $(SRCS:.c=.o)

# Target executable
TARGET = mihenk

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
