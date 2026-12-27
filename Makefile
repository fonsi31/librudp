.PHONY: test clean fuzz socket_test
CFLAGS = -Wall -Wextra -Werror -fsanitize=address,undefined

test: test_codec
	./test_codec

fuzz: fuzz_decode
	./fuzz_decode -max_total_time=60

socket: socket_test
	./socket_test

fuzz_decode: src/codec.c tests/fuzz_decode.c include/rudp.h
	clang -g -fsanitize=fuzzer,address,undefined -Iinclude src/codec.c tests/fuzz_decode.c -o fuzz_decode

test_codec: src/codec.c tests/test_codec.c include/rudp.h
	gcc $(CFLAGS) -Iinclude src/codec.c tests/test_codec.c -o test_codec

socket_test: src/codec.c src/socket.c include/rudp.h
	gcc $(CFLAGS) -Iinclude src/codec.c src/socket.c -o socket_test

gen_vector: tools/gen_vector.py
	PYTHONPATH=/mnt/c/dev/7wd python3 tools/gen_vector.py

clean:
	rm test_codec