// MacDefs.h - Old Version
// © Copyright 1984 Consulair Corp

#define MacdefsLoaded

  typedef	char *Ptr;
  typedef	char **Handle;	
  typedef	int (*ProcPtr)();
  typedef struct
    {
    char count;
    char s[255];
    } Str255;
  
  #define VHSelect int;
  
    union Point
      {
      short	vh[2];
      long	l;
      };
  
  #define Point union Point
  
  #define	V	0
  #define	H	1
  #define	v	vh[0]
  #define	h	vh[1]
  
  union Rect
    {
    struct
      {
      short	top;
      short	left;
      short	bottom;
      short	right;
      } R0;
    struct
      {
      Point	topLeft;
      Point	botRight;
      } R1;
    };
  
  #define Rect union Rect
  #define	top	R0.top
  #define	left	R0.left
  #define	bottom	R0.bottom
  #define	right	R0.right
  #define	topLeft	R1.topLeft
  #define	botRight R1.botRight


