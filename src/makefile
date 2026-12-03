LIBJALALIPATH = ../../jcal/sources/libjalali
LIBJALALI.a = ../../neojcal-build/libjalali/.libs/libjalali.a
CFLAGS = -municode -Wall -Wl,--subsystem,windows -lgdi32 -mwin32 -mwindows -lcomctl32

irancal.exe: irancal.c resource.h irancal.res month.o ${LIBJALALI.a}
	gcc -std=c11 -Os -I${LIBJALALIPATH} irancal.c irancal.res month.o ${LIBJALALI.a} -o irancal.exe ${CFLAGS}

irancal.res: irancal.rc resource.h
	windres -O coff -i irancal.rc -o irancal.res

month.o: month.c month.h
	gcc -std=c11 -Os -c month.c -o month.o

debug_month.o: month.c month.h
	gcc -std=c11 -Og -g -c month.c -o debug_month.o
debug: irancal.c resource.h irancal.res debug_month.o ${LIBJALALI.a}
	gcc -std=c11 -Og -g -I${LIBJALALIPATH} irancal.c irancal.res debug_month.o ${LIBJALALI.a} -o debug_irancal.exe ${CFLAGS} -DDEBUG

release: irancal.exe
	strip irancal.exe
clean:
	rm -f irancal.exe debug_irancal.exe irancal.res month.o debug_month.o irancal.zip

irancal.zip: release
	mkdir -p irancal
	cp irancal.exe Vazir-Code-Extra-Height.ttf Vazir-Code-License.txt irancal/
	7z a irancal.zip irancal/
	rm -rf irancal/

.PHONY: release debug clean
