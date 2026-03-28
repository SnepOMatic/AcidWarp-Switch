/* ACID WARP (c)Copyright 1992, 1993 by Noah Spurrier
 * All Rights reserved. Private Proprietary Source Code by Noah Spurrier
 * Ported to Linux by Steven Wills
 * Ported to SDL by Boris Gjenero
 * Ported to Android, iOS / iPadOS, macOS, Linux, Windows by Matthew Zavislak
 */

#include <switch.h>
#include <SDL3/SDL.h>
PadState pad;
Thread thread;
void threadFunc1(void* arg);

extern "C" void userAppInit()
{
    Result rc;
    rc = threadCreate(&thread, threadFunc1, NULL, NULL, 0x10000, 0x30, -2);

    if (R_SUCCEEDED(rc))
    {
        threadStart(&thread);
    }
	
}

void threadFunc1(void* arg)
{
	padConfigureInput(1, HidNpadStyleSet_NpadStandard);
	
    padInitializeDefault(&pad);
	
	bool loopy = true;
	int cnt = 0;

    while (loopy)
    {
		svcSleepThread(500000000ull); // 1s
        
		// Scan the gamepad.
		padUpdate(&pad);

		// padGetButtonsDown returns the set of buttons that have been newly pressed in this frame compared to the previous one
		u64 kDown = padGetButtonsDown(&pad);

		if (kDown & HidNpadButton_Plus) 
		{
			loopy = false;
		}
		if (cnt > 10)
			loopy = false;
		
		consoleUpdate(NULL);
		cnt++;
    }
	
	threadClose(&thread);
	consoleExit(NULL);
	SDL_Quit();
}

extern "C" void userAppExit()
{
	SDL_Log("Exiting :(");
}
