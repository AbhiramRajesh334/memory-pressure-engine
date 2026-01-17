obj-m += mem_engine.o

mem_engine-objs := core.o mem_stats.o proc_if.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
