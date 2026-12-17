CC := gcc

system_test:system_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

fork_test:fork_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@
fork_fd_test:fork_fd_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@


secondFloor:secondFloor.c
	-$(CC) -o $@ $^

execve_test:execve_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@
 
fork_execve_test:fork_execve_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

waitpid_test:waitpid_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pstree_test:pstree_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@
perror_test:perror_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@
errno_test:errno_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

secondFloor_block:secondFloor_block.c
	-$(CC) -o $@ $^

orphan_process_test:orphan_process_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_pipe_test:unnamed_pipe_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

fifo_read:fifo_read.c
	-$(CC) -o $@ $^

fifo_write:fifo_write.c
	-$(CC) -o $@ $^

shared_mem:shared_mem.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

shared_mem_block:shared_mem_block.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

father_son_mq_test:father_son_mq_test.c
	-$(CC) -o $@ $^

consumer:consumer.c
	-$(CC) -o $@ $^

producer:producer.c
	-$(CC) -o $@ $^

signal_test:signal_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@