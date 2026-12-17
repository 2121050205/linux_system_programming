CC:=gcc
create_test: create_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

terminate: terminate.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_detach_test: pthread_detach_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_cancel_deferred_test: pthread_cancel_deferred_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_cancel_async_test: pthread_cancel_async_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_cancel_disabled_test: pthread_cancel_disabled_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@ 

race_condition_test: race_condition_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_mutex_lock: pthread_mutex_lock.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_wrlock_only_rlock: pthread_wrlock_only_rlock.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_wrlock_test: pthread_wrlock_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_wrlock_alternate_test: pthread_wrlock_alternate_test.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@
pthread_wrlock_writer_hungry: pthread_wrlock_writer_hungry.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_wrlock_writer_hungry_solved: pthread_wrlock_writer_hungry_solved.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

pthread_cond_var: pthread_cond_var.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_sem_bin_thread_condition: unnamed_sem_bin_thread_condition.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_sem_bin_process_condition: unnamed_sem_bin_process_condition.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_sem_bin_process: unnamed_sem_bin_process.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_sem_bin_process_illegal: unnamed_sem_bin_process_illegal.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_sem_bin_process_isolate: unnamed_sem_bin_process_isolate.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_sem_count_thread: unnamed_sem_count_thread.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

unnamed_sem_count_process: unnamed_sem_count_process.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

named_sem_bin_process: named_sem_bin_process.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

named_sem_count_process: named_sem_count_process.c
	-$(CC) -o $@ $^
	-./$@
	-rm ./$@

thread_pool_test: thread_pool_test.c
	-$(CC) -o $@ $^ `pkg-config --cflags --libs glib-2.0`
	-./$@
	-rm ./$@