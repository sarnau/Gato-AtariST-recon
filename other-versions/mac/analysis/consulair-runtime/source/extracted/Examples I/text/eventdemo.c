/****************************************************************/
/*								*/
/*								*/
/*			eventDemo.c				*/
/*								*/
/*		    Event Manager Demo				*/
/*								*/
/*	 Copyright (C) 1984 Consulair Corporation.		*/
/*		  All Rights Reserved				*/
/*								*/
/*								*/
/*		***Sep 21, 1984 6:12 PM***			*/
/*								*/
/*								*/
/****************************************************************/
#Options -N Z

#include "stdio.h"
#include "macdefs.h"
#include "events.h"
  
main()
  {
  char c;
  char result;
  EventRecord event;
  while (1)
    {
    if (#EventAvail(keyDownMask, &event))
      {
      if ((c = getchar()) == '.') exit(0);
      if (c == ' ') while (getchar() != '\r');
      }
      
    result = #GetNextEvent(~keyDownMask, &event);
    if (event.what != nullEvent)
      {
      printf("\r");
      if (result) printf("+ ");
      else printf("- ");
      printf("%2X, Mess = %8x, When = %8x, Mod = %4x, (x, y) = (%d,%d)",
        event.what, event.message, event.when, event.modifiers, event.where.h, event.where.v);
      if (event.what==updateEvt)
        {
	#BeginUpdate(event.message);
	#EndUpdate(event.message);
	}
      }
    else printf(".");
    }
  }



