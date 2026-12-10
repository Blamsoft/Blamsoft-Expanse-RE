#include "Jukebox.h"
#include "debug.h"

#if BLAM_DEBUG & __APPLE__

#elif BLAM_DEBUG
#include <windows.h>
#include <iostream>
HANDLE console;

void SetupDebug(void) {
	//FreeConsole();
	AllocConsole();
	//console = GetStdHandle(STD_OUTPUT_HANDLE);
	console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE,		// read/write
										FILE_SHARE_READ | FILE_SHARE_WRITE, // shared 
										NULL,								// default security attributes 
										CONSOLE_TEXTMODE_BUFFER,			// must be TEXTMODE 
										NULL);
	SetConsoleActiveScreenBuffer(console);
	COORD c;
	c.X = 1100;
    c.Y = 1100;
    SetConsoleScreenBufferSize(console, c);
    SMALL_RECT windowSize = {0, 0, 150, 250};
    SetConsoleWindowInfo(console, TRUE, &windowSize);
}

void WriteDebug(const char *s, ...) {
	unsigned long num;
	char debugString[2048];
	va_list arglist;
	va_start(arglist, s);
	vsprintf_s(debugString, s, arglist);
	va_end(arglist);	
	WriteConsole(console, debugString, (DWORD)strlen(debugString), &num, NULL);
}
#endif
