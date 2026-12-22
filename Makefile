.PHONY: test clean
CFLAGS = -Wall -Wextra -Werror -fsanitize=address,undefined

test: test_codec
	./test_codec

test_codec: src/codec.c tests/test_codec.c include/rudp.h
	gcc $(CFLAGS) -Iinclude src/codec.c tests/test_codec.c -o test_codec

gen_vector: tools/gen_vector.py
	PYTHONPATH=/mnt/c/dev/7wd python3 tools/gen_vector.py

clean:
	rm test_codec