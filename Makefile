TARGET:myShell
myShell:MyShellMain.o MyShellFunction.o
	gcc MyShellMain.o MyShellFunction.o -o myShell
MyShellFunction.o:MyShellFunction.c
	gcc -c MyShellFunction.c -o MyShellFunction.o
MyShellMain.o:MyShellMain.c
	gcc -c MyShellMain.c -o MyShellMain.o
clean:
	rm MyShellMain.o
	rm MyShellFunction.o
	rm myShell