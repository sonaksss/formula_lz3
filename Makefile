SRCS = main.c \
       $(wildcard N/*.c) \
       $(wildcard Z/*.c) \
       $(wildcard Q/*.c) \
       $(wildcard F/*.c) \
       $(wildcard F/core/*.c)
TEST = test_main.c \
       $(wildcard N/*.c) \
       $(wildcard Z/*.c) \
       $(wildcard Q/*.c) \
       $(wildcard F/*.c) \
       $(wildcard F/core/*.c)

.PHONY: all clean
all:
	gcc -fno-common -std=c11 -g -Wall -Werror  $(SRCS) -o dm
	gcc -fno-common -std=c11 -g -Wall -Werror  $(TEST) -o dt
clean:
	rm -f dm dt
