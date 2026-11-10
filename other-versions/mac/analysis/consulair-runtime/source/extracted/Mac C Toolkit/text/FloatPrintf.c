// floatPrintf.c
// © Copyright 1985 by Consulair Corporation, all rights reserved
// included by stdlib.c for floating point formatting

  typedef struct
    {
    short sign;
    short exp;
    char count;
    unsigned char sig[18];
    } DecRec;
   
  static int X2D(source, dest, format)
    DecRec *dest;
    extended *source;
    short *format;
    {
    #asm
    move.l d2,-(sp)		; format
    move.l d0,-(sp)		; source
    move.l d1,-(sp)		; dest
    move #$000B,-(sp)		; fx2dec
    dc.w $A9EB			; pack4
    #endasm
    }
  
  char floatToStr(strPtr, value, eFlag, gFlag, precision, plusFlag, spaceFlag, poundFlag)
    char **strPtr;
    extended *value;
    short plusFlag, spaceFlag, poundFlag, precision;
    char eFlag;
    char gFlag;
    {
    char *dotpos, *str, **origStr;
    char signChar;
    short i,j,len;
    DecRec result;
    
    struct{
      char style;
      char fill;
      short digits;
      } format;
	
    origStr = strPtr;
    str = *strPtr;
    
    if (eFlag) {format.style = 0; format.digits = precision+1;}
    else {format.style = 1; format.digits = precision;}
    X2D(value, &result, &format);
    signChar = 0;
    if (result.sign & 0xFF00) signChar = '-';
    else
      if (plusFlag) signChar = '+';
      else if (spaceFlag) signChar = ' ';
    switch (result.sig[0])
      {
      case '?': {*str++ = '?'; break}
      case 'n':
      case 'N':
	strncpy(str, "NAN(", 4);
	str += 4;
	str = numToStr(str, (long)(((unsigned char *)value)[3]), 10);
	*str++ = ')';
	break;
      case 'i':
      case 'I':
	strncpy(str, "INF", 3);
	str += 3;
	break;
      case '0': 
	result.exp = 0;
	result.count = 1;
      default: // i hope it's a number
	dotpos = 0;
	if (eFlag)
	  {
	  len = result.count;
	  result.exp += len-1;	// move decimal point
	  if (gFlag)
	    if ((result.exp <= precision) && (result.exp >= -3))
	      return (floatToStr(origStr, value, 0, gFlag,
		precision - result.exp, plusFlag, spaceFlag, poundFlag));
	  *str++ = result.sig[0];
	  i = 1;
	  }
	else
	  {
	  if ((len = -result.exp) >= result.count)
	    {
	    *str++ = '0';
	    *str++ = '.'; dotpos = str;
	    while (len > result.count) { *str++ = '0'; len-=1;}
	    len++;
	    }
	  i = 0;
	  }
	
	
	j = result.count;
	while (1)
	  {
	  if (j == len) {*str++ = '.'; dotpos = str;}
	  if (i >= result.count) break;
	  *str++ = result.sig[i];
	  i+=1;
	  j-=1;
	  }
	if (!dotpos) {*str++ = '.'; dotpos = str;}
	if ((gFlag) && (!poundFlag)) 
	  {
	  while (str[-1] == '0') str -=1;
	  if (str[-1] == '.') str -=1;
	  }
	else
	  {
	  if (precision == 0) {if (!poundFlag) dotpos -= 1;}
	  else
	    while ((str - dotpos) < precision) *str++ = '0';
	  if (dotpos) str = dotpos+precision;
	  }
	if (eFlag)
	  {
	  *str++ = eFlag;
	  if (result.exp >= 0) *str++ = '+';
	  else {*str++ = '-'; result.exp = -result.exp;}
	  if (result.exp <= 9) *str++ = '0';
	  str = numToStr(str, (long)result.exp, 10);
	  }
      }
    *strPtr = str;
    return signChar;
    }

  static D2X(decrec, ext)
    DecRec *decrec;
    extended *ext;
    {
    #asm
    MOVE.L D0,-(SP)
    MOVE.L D1,-(SP)
    MOVE #9,-(SP)		; FFEXT+FOD2B
    DC.W $A9EB		; PACK4
    #endasm
    }
      
  static char scanStr(str, result)
    char *str;
    DecRec *result;
    {
    short index;
    short validPrefix;
    index = 0;
    Str2Dec(str, &index, result, &validPrefix);
    return validPrefix;
    }
  
  inputFloat(stream, targetPtr, width, Size, suppress)
    STREAM stream;
    char *targetPtr; // points to target
    short width;
    short Size; // 1 = float, 0 = double, 2 = short, 3 = ext, 4 = comp
    char suppress;
    {
    char buffer[MAXLINE+1];
    char *str;
    extended temp;
    DecRec result;
    str = buffer;
    if (width == 0) width = MAXLINE;
    while (width > 0)
      {
      if ((*str = currc(stream)) == 0) break;
      str[1] = 0;
      if (!scanStr(buffer, &result)) break;
      nextc(stream);
      str +=1;
      }
    if (!suppress)
      if (str != buffer)
	{
	*str = 0;
	scanStr(buffer, &result);
	D2X(&result, &temp);
	switch (Size)
	  {
	  case 0: *(float *)targetPtr = temp; break;
	  case 2: *(double *)targetPtr = temp; break;
	  case 3: *(extended *)targetPtr = temp; break;
	  case 4: *(comp *)targetPtr = temp; break;
	  }
	}
    return (str - buffer);
    }
