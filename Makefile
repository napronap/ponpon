# MMD: generate dependency tree .d files
# MP: ignore empty targets
CC = clang -MMD -MP
CFLAGS = --std=c23 -I vendor/raylib-6.2_win64_mingw-w64/include
LDLIBS = vendor/raylib-6.2_win64_mingw-w64/lib/libraylib.a -lwinmm -lgdi32

sources = $(wildcard src/*.c)
objects = $(patsubst src/%.c,intermediate/%.o,$(sources))

# pipe: this is necessary (bin or intermediate dirs)
# $^: all prereqs
bin/ponpon.exe: $(objects) | bin
	$(CC) $^ $(LDLIBS) -o $@

# $<: first prereq
# $@: target
intermediate/%.o: src/%.c | intermediate
	$(CC) $(CFLAGS) $< -c -o $@

intermediate bin:
	mkdir -p $@

# paste here those generated targets?
-include $(objects:.o=.d)

# "clean is not a file"
.PHONY: clean run

clean:
	rm -rf intermediate bin

run:
	bin/ponpon.exe