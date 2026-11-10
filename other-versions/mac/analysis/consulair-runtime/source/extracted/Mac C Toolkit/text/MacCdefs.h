//	MacCDefs.h
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

// channel decls
  
  #define numchannels 7
  #define serialdevice 0
  #define diskdevice 2
  
  #define resource_fork 0xF0
  
  #define tty 0
  #define consoleout -1
  #define sioAout -7
  #define sioAin -6
  #define sioActl sioAout
  #define sioBout -9
  #define sioBin -8
  #define sioBctl sioBout
  

/* CHARACTER DEFINITIONS */
  
  #define BS 8
  #define TAB 9
  #define LF 10
  #define CR 13
  #define eol CR
  #define ESC 27
  #define DEL 127
  #define SPACE 32

typedef struct P_Str
  {
  char count;
  char contents[255];
  } P_Str;



