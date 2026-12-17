CC:=gcc
num_endianess_convert: num_endianess_convert.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

inet_endian_convert: inet_endian_convert.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

single_connect_server: single_connect_server.c
	-$(CC) -o $@ $^

single_connect_client: single_connect_client.c
	-$(CC) -o $@ $^

without_buf_test: without_buf_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

multi_connect_threads_client: multi_connect_threads_client.c
	-$(CC) -o $@ $^


multi_connect_threads_server: multi_connect_threads_server.c
	-$(CC) -o $@ $^

multi_connect_process_server: multi_connect_process_server.c
	-$(CC) -o $@ $^

multi_connect_process_client: multi_connect_process_client.c
	-$(CC) -o $@ $^

udp_server: udp_server.c
	-$(CC) -o $@ $^

udp_client: udp_client.c
	-$(CC) -o $@ $^