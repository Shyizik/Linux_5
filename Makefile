obj-m += hello1.o hello2.o

# Вказуємо шлях до заголовків
ccflags-y := -I$(src)/inc

all:
	make -C ~/repos/linux-stable M=$(PWD) modules

clean:
	make -C ~/repos/linux-stable M=$(PWD) clean
