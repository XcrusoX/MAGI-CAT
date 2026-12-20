CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Werror

all: bin/magi-cat

bin/magi-cat: src/main.cpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@

test: bin/magi-cat
	dd if=/dev/urandom of=/tmp/magi_cat_test.bin bs=4096 count=3 status=none
	./bin/magi-cat /tmp/magi_cat_test.bin > /tmp/magi_cat_out.bin
	cmp -s /tmp/magi_cat_test.bin /tmp/magi_cat_out.bin
	! ./bin/magi-cat /tmp/nonexistent_magi_cat_file 2>/dev/null
	rm -f /tmp/magi_cat_test.bin /tmp/magi_cat_out.bin

clean:
	rm -rf bin
