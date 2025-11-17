cc=gcc
target=main
obj=main.o sub.o add.o

$(target):$(obj)
	$(cc) -o $(target) $(obj)

%.o : %.c
	$(cc) -c $< -o $@

clean:
	rm $(target) $(obj)
