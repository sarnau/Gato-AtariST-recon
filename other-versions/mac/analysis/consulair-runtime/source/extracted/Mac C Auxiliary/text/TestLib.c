/****************************************************************/
/*								*/
/*								*/
/*			testlib.c				*/
/*								*/
/*		Mac C Library Test Program.			*/
/*								*/
/*	Copyright (C) 1984 Consulair Corporation.		*/
/*		  All Rights Reserved				*/
/*								*/
/*								*/
/*								*/
/****************************************************************/


/* declarations */

  #Options F=1000 Z
  
  #include "stdio.h"
  
  #define CR '\r'
  
/* Code */
  
  #define testlibC(routine) testcf(routine, "routine"); // 
  
  char pause(str)
    {
    char c;
    if (str) 
      {
      puts("\r\rTest \"");
      puts(str);
      puts("\" ? ");
      };
    if ((c=getchar()) ==  '.') 
      {
      unlink("testLibFile");
      exit(0);
      };
    if (str) printf("%s\r", (c == '\r')? "Yes":"No");
    else printf("\r");
    return(c);
    }
  
  testcf(routine, routinename)
    char (*routine)();
    char *routinename;
    {
    char c;
    unsigned short i, j;
    
    if (pause(routinename) != '\r') return;
    printf("\r       ");
    for (i = 0; i < 16; i+=1) printf("  %2x", i);
      printf("\r");
      for (i = 0; i < 16; i+=1)
	{
	printf("\r  %2x:  ", i);
	for (j = 0; j < 16; j+=1) 
	  printf("  %2x", (*routine)(i*16+j));
	}
    if (pause(0) != '\r') return;
    printf("\r\r       ");
    for (i = 0; i < 16; i+=1) printf("%4x", i);
      printf("\r");
      for (i = 0; i < 16; i+=1)
	{
	printf("\r %2x:  ", i);
	for (j = 0; j < 16; j+=1) 
	  {
	  c = (*routine)(i*16+j);
	  printf("   %c", ((c < ' ')? ((c == 0)? '.':'*'): (c > 0x7f)? '*':c));
	  }
	}
    printf("\r");
    }
  
  testStr(routine, routinename, pstr1, pstr2, count)
    char *(*routine)();
    char *routinename;
    char *pstr1, *pstr2;
    int count;
    {
    char *result;
    if (pause(routinename) != '\r') return(0);
    printCount(count);
    printStr(pstr1);
    printStr(pstr2);
    if (routine == 0) return (1);
    result = (*routine)(pstr1, pstr2, count);
    printf("\r Rslt: %s", result);
    }
  
  printCount(count)
    int count;
    {
    if (count > 0) printf("\r Count: %d", count);
    };
  
  printStr(str)
    char *str;
    {
    if (str) printf("\r Str: %s", str);
    };
  
  main()
    {
    int c;
    char line[MAXLINE]
    char c1;
    short s;
    int i, x;
    FILE file;
    
    puts("This is the Test Program\rIt will echo characters: ");
    while ((c = getchar()) != '\r') putchar(c);
    putchar('\r');
    
      
      
      testlibC(isupper) char isupper(c) -- return non-zero if 'A' <= c <= 'Z'
      testlibC(islower) char islower(c) -- return non-zero if 'a' <= c <= 'z'
      testlibC(isalpha) char isalpha(c) -- return non-zero if 'a' <= c <= 'z' or 'A' <= c <= 'Z'
      testlibC(isdigit) char isdigit(c) -- return non-zero if '0' <= c <= '9'
      testlibC(isspace) char isspace(c) -- return non-zero if c = SPACE, TAB, or NL (LF)
      testlibC(toupper) char toupper(c) -- return c or upper case value of c 
      testlibC(tolower)  char tolower(c) -- return c or upper case value of c 
      
      
      // char *index(s, c) -- return 0 or pointer to first occurrence of c in s
	// int Index(s, c) -- return -1 or index of first occurrence of c in s
	// char *rindex(s, c) -- return 0 or pointer to last occurrence of c in s
	
	// int Rindex(s, c) -- return -1 or index of last occurrence of c in s
	{
	char *str;
	str = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyZ0123456789";
	if (testStr(0, "index", str, 0, 0))
	  {
	  printf("\r base addr = %x", str);
	  printf("\r  A = %x, a = %x, 9 = %x, . = %x",
	    index(str, 'A'),
	    index(str, 'a'),
	    index(str, '9'),
	    index(str, '.'));
	  }
	
	if (testStr(0, "Index", str, 0, 0))
	  {
	  printf("\r  A = %d,  a = %d, 9 = %d, . = %d",
	    Index(str, 'A'),
	    Index(str, 'a'),
	    Index(str, '9'),
	    Index(str, '.'));
	  }
	
	if (testStr(0, "rindex", str, 0, 0))
	  {
	  printf("\r base addr = %x", str);
	  printf("\r  Z = %x, a = %x, 9 = %x, . = %x",
	    rindex(str, 'Z'),
	    rindex(str, 'a'),
	    rindex(str, '9'),
	    rindex(str, '.'));
	  }
	
	if (testStr(0, "Rindex", str, 0, 0))
	  {
	  printf("\r  Z = %d,  a = %d, 9 = %d, . = %d",
	    Rindex(str, 'Z'),
	    Rindex(str, 'a'),
	    Rindex(str, '9'),
	    Rindex(str, '.'));
	  }
	}
      
      // char *strsave(s) -- returns address of a copy of s (uses malloc())
	{
	char *str;
	str = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
	testStr(strsave, "strsave", str, 0, 0);
	}
      
      // char *strcat(s1, s2)	-- appends s2 onto s1
	{
	char *str1, *str2;
	str1 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
	str2 = "abcdefghijklmnopqrstuvwxyz0123456789";
	str1[26] = 0;
	testStr(strcat, "strcat", str1, str2, 0);
	str1[26] = 0;
	testStr(strncat, "strncat", str1, str2, 26);
	}
      
      
      // char *strcmp(s1, s2) -- compares s1 to s2.
      
	// returns 0 if equal, -1 if s1 < s2, 1 if s1 > s2.
	// char *strncmp(s1, s2, n) -- like strcmp, but compares up to n characters
	{
	char *str1, *str2;
	str1 = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	str2 = "ABCDEFGHIJklmnopqrstuvwxyz";
	if (testStr(0, "strcmp", str1, str2, 0))
	  {
	  printf("\r result = %d\r", strcmp(str1, str2));
	  printStr(str1); printStr(str1);
	    printf("\r result = %d\r", strcmp(str1, str1));
	  printStr(str2); printStr(str1);
	    printf("\r result = %d\r", strcmp(str2, str1));
	  }
	
	if (testStr(0, "strncmp", str1, str2, 1))
	  {
	  printf("\r result = %d\r", strncmp(str1, str2, 1));
	  printCount(10); printStr(str1); printStr(str2);
	    printf("\r result = %d\r", strncmp(str1, str2, 10));
	  printCount(11); printStr(str1); printStr(str2);
	    printf("\r result = %d\r", strcmp(str1, str2, 11));
	  printCount(1100); printStr(str1); printStr(str2);
	    printf("\r result = %d\r", strcmp(str1, str2, 1100));
	  }
	}
      
      // char *strcpy(s1, s2) -- copy str2 to str1.
	
	{
	// char *strncpy(s1, s2, n) -- copies n characters of s2 to s1.
	// 		 if length s2 < n, then s1 will be null padded.
	char *str1, *str2;
	str1 = calloc(100, 1);
	str2 = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	testStr(strcpy, "strcpy", str1, str2, 0);
	
	free(str1);
	str1 = calloc(100, 1);
	if (testStr(strncpy, "strncpy", str1, str2, 1))
	
	  {
	  free(str1);
	  str1 = calloc(100, 1);
	  printf("\r Count = 0"); printStr(str1); printStr(str2);
	    printf("\r result = %s\r", strncpy(str1, str2, 0));
	  
	  free(str1);
	  str1 = calloc(100, 1);
	  printCount(1); printStr(str1); printStr(str2);
	    printf("\r result = %s\r", strncpy(str1, str2, 1));
	  
	  free(str1);
	  str1 = calloc(100, 1);
	  printCount(10); printStr(str1); printStr(str2);
	    printf("\r result = %s", strncpy(str1, str2, 10));
	  };
	
	
	free(str1);
	}
      
      // char *strlen(s) -- returns length of s
	{
	char *str;
	str = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	if (testStr(0, "strlen", str, 0, 0))
	  {
	  printf("\r result = %d\r", strlen(str));
	  printf("\r strlen of EMPTY string = %d", strlen(""));
	  printf("\r strlen of NULL string = %d", strlen(0));
	  };
	}
      
      // CtoPstr and PtoCstr
	if (pause("String Conversion") == CR)
	  {
	  char *Cstr;
	  struct P_Str
	    {
	    char count;
	    char contents[255];
	    } *Pstr;
	  
	  Cstr = "ABCDEFG";
	  printf("\rC String = %s", Cstr);
	  Pstr = (struct P_Str *)CtoPstr(Cstr);
	  printf("\rP String = ");
	  for (i = 0; i < Pstr->count; ++i) putchar(Pstr->contents[i]);
	  printf("\rC String = %s", Cstr = PtoCstr(Pstr));
	  };
      
      
      // int atoi(str) -- returns numeric conversion of number in str, radix = 10.
	// long atol(str) -- like atoi but returns long
	{
	char *str1, *str2;
	if (pause("atoi") == CR)
	  {
	  str1 = "0";
	  printf("\r\ratoi");
	  printf("\r  0 = %d", atoi("0"));
	  printf("\r  1 = %d", atoi("1"));
	  printf("\r  10 = %d", atoi("10"));
	  printf("\r  10000 = %d", atoi("10000"));
	  printf("\r  1000000 = %d", atoi("1000000"));
	  }
	}
      
      
      // scanf(format [, pointer]...) -- formatted input (see Kernighan and Ritchie)
	// sscanf(s, format [, pointer]...) -- formatted input (see Kernighan and Ritchie)
	// fscanf(file, format [, pointer]...) -- formatted input (see Kernighan and Ritchie)
	{
	char *str;
	if (pause("scanf") == CR)
	  {
	  puts("\r  enter \"56789 0123 45a72\": ");
	  
	    i = 0; x = 0; line[0] = 0; c1 = 0; s = 0;
	    scanf("%2d %3ld %*d %2s %c %2hd", &i, &x, line, &c1, &s);
	    puts("\r should print:  ");
	    puts("\"i = 56, x = 789, str = 45, c = a, s = 72\"");
	    printf("\r                 ");
	    printf("i = %d, x = %ld, str = %s, c = %c, s = %u\r", i, x, line, c1, s);
	  
	  puts("\rsscanf test:  ");
	  str = "56789 0123 45a72";
	  
	    i = 0; x = 0; line[0] = 0; c1 = 0; s = 0;
	    sscanf(str, "%2d %3ld %*d %2s %c %2hd", &i, &x, line, &c1, &s);
	    printf("  i = %d, x = %d, str = %s, c = %c, s = %u\r", i, x, line, c1, s);
	  
	  puts("\rfscanf test:  ");
	  file = creat("testLibFile", 7);
	  fputs(str, file);
	  close(file);
	  file = fopen("testLibFile", "r");
	    
	    i = 0; x = 0; line[0] = 0; c1 = 0; s = 0;
	    fscanf(file, "%2d %3ld %*d %2s %c %2hd", &i, &x, line, &c1, &s);
	    printf("  i = %d, x = %d, str = %s, c = %c, s = %u\r", i, x, line, c1, s);
	  close(file);
	  }
	}
      
      
      // sprintf(s, format [, arg]...) -- formatted output (see Kernighan and Ritchie)
	{
	char str[MAXLINE+1];
	if (pause("Sprintf") == CR)
	  {
	  i = 56; x = 789; c1 = 'a'; s = 72;
	  strcpy(line,"45");
	  sprintf(str,"i = %d, x = %d, str = %s, c1 = %c, s = %u", i, x, line, c1, s);
	  printf("\r result:  %s", str);
	  }
	}
      
      // fprintf(file, format [, arg]...) -- formatted output (see Kernighan and Ritchie)
	{
	if (pause("fprintf") == CR)
	  {
	  i = 56; x = 789;  c1 = 'a'; s = 72;
	  strcpy(line,"45");
	  file = creat("testLibFile", 7);
	  fprintf(file,"i = %d, x = %d, str = %s, c1 = %c, s = %u", i, x, line, c1, s);
	  close(file);
	  file = fopen("testLibFile", "r");
	  printf("\r result:  ");
	  while ((c = getc(file)) > 0) putchar(c);
	  close(file);
	  }
	}
      
      
      // int getw(file) -- returns next word from file, ignores end-of-file.
      if (pause("getw") == CR)
	{
	file = open("testLibFile", 2);
	putw(0, file); putw(1, file); putw(2, file); putw(3, file);
	putw(500, file); putw(501, file); putw(502, file); putw(503, file);
	lseek(file, 0, 0);
	printf("This should print: 0, 1, 2, 3, 500, 501, 502, 503\r");
	printf("                  ");
	printf(" %d,", getw(file));
	printf(" %d,", getw(file));
	printf(" %d,", getw(file));
	printf(" %d,", getw(file));
	printf(" %d,", getw(file));
	printf(" %d,", getw(file));
	printf(" %d,", getw(file));
	printf(" %d,", getw(file));
	close(file);
	}
      
      
      // int getl(file) -- returns next word from file, ignores end-of-file.
      if (pause("getl") == CR)
	{
	file = open("testLibFile", 2);
	putl(0, file); putl(1, file); putl(2, file); putl(3, file);
	putl(500, file); putl(501, file); putl(100502, file); putl(500503, file);
	lseek(file, 0, 0);
	printf("This should print: 0, 1, 2, 3, 500, 501, 100502, 500503\r");
	printf("                  ");
	printf(" %d,", getl(file));
	printf(" %d,", getl(file));
	printf(" %d,", getl(file));
	printf(" %d,", getl(file));
	printf(" %d,", getl(file));
	printf(" %d,", getl(file));
	printf(" %d,", getl(file));
	printf(" %d,", getl(file));
	close(file);
	}
      
      
      // int fgets(file).
      
      if (pause("fgets") == CR)
	{
	char str[MAXLINE+1];
	file = open("testLibFile", 2);
	fputs("Jack and Jill went up the hill\rTo fetch a pail of water", file);
	lseek(file, 0, 0);
	printf("This should print: Jack and Jill went up the hill\r");
	printf("                  ");
	printf(" %s", fgets(str, 100, file));
	printf("\rThis should print: To fetch a pail\r");
	printf("                  ");
	printf(" %s", fgets(str, 16, file));
	printf("\rFile is %sat End of FIle", feof(file)? "":"Not ");
	printf("\rThis should print:  of water\r");
	printf("                  ");
	printf(" %s", fgets(str, 16, file));
	printf("\rFile is %sat End of File", feof(file)? "":"Not ");
	printf("\rnext call on fgets = %x", fgets(str, 16, file));
	close(file);
	}
      
      
      // int ungetc(c, file) -- puts c back onto file (one character maximum).
	if (pause("ungetc") == CR)
	  {
	  file = open("testLibFile", 2);
	  write(file, "ABCDEFG", 7);
	  seteof(file);
	  lseek(file, 0, 0);
	  printf("This should print: ABCDEFG\r");
	  printf("                   ");
	  c = getc(file);
	  do
	    {
	    ungetc(c, file);
	    printf("%1c", getc(file));
	    } while ((c = getc(file)) != EOF);
	  close(file);
	  }
      
      
      // unlink(name) -- deletes file identified by 'name' from disk UNLESS IT IS OPEN.
      
	if (pause("unlink") == CR)
	  {
	  unlink("testLibFile");
	  file = open("testLibFile", 0);
	  if (file >= 0)
	    {
	    printf(" -- Failed\r");
	    close(file);
	    }
	  else printf(" -- OK\r");
	  }
      
      // long read(file, buffer, n) -- reads up to n bytes from file into buffer.
      
	if (pause("read/write") == CR)
	  {
	  char *str;
	  int count;
	  str = calloc(100, 1);
	  file = open("testLibFile", 2);
	  write(file, "ABCDEFG", 7);
	  seteof(file);
	  lseek(file, 0, 0);
	  printf("This should print: 7: ABCDEFG\r");
	  printf("                   ");
	  printf("%d", read(file, str, 100));
	  printf(": %s", str);
	  
	  printf("\r\rfread, fwrite\r");
	  free(str);
	  str = calloc(100, 1);
	  lseek(file, 0, 0);
	  printf("This should print: 3: ABCDEF\r");
	  printf("                   ");
	  count =  fread(str, 2, 4, file);
	  str[count*2] = 0;
	  printf("%d", count);
	  printf(": %s\r", str);
	  seteof(file);
	  
	  lseek(file, 0, 0);
	  fwrite("ABCDEFGH", 2, 4, file);
	  lseek(file, 0, 0);
	  printf("This should print: 4: ABCDEFGH\r");
	  printf("                   ");
	  printf("%d", fread(str, 2, 6, file));
	  printf(": %s", str);
	  close(file);
	  }
      
      
      // long lseek(file, offset, mode) -- positions file according to mode:
      
	if (pause("seek/tell") == CR)
	  {
	  char *str;
	  file = open("testLibFile", 2);
	  fwrite("ABCDEFGH", 2, 4, file);
	  seteof(file);
	  lseek(file, 0, 0);
	  printf("This should print: 8, 0, 4, 4\r");
	  printf("                   ");
	  lseek(file, 0, 2);
	    printf("%d", tell(file));
	  lseek(file, 0, 0);
	    printf(", %d", tell(file));
	  lseek(file, 4, 1);
	    printf(", %d", tell(file));
	  lseek(file, 0, 2);
	    lseek(file, -4, 1);
	    printf(", %d", tell(file));
	  close(file);
	  }
      
      // swap(a, b) -- exchanges the contents of the long locations addressed by a and b.
      if (pause("swap") == CR)
	{
	char *ptra, *ptrb;
	ptra = (char *)&ptrb;
	ptrb = (char *)&ptra;
	printf("Pointers are:         %x, %x\r", ptra, ptrb);
	swap(&ptra, &ptrb);
	printf("Swapped Pointers are: %x, %x", ptra, ptrb);
	}
      
      if (pause("printf") == CR)
	{
	printf("\rThe following line pairs should match:");
	printf("\r11 1 0 1");
	x = -3+4*5-6;	printf("\r%d ", x);
	x = 3+4%5-6;	printf("%d ", x);
	x = -3*4%-6/5;	printf("%d ", x);
	x = (7+6)%5/2;	printf("%d", x);
	
	printf("\r\r1 2  3   4    5     6 00000078       9");
	printf("\r%1d%2d%3d%4d%5d%6d %07d%-08d%-9d", 1,2,3,4,5,6,7,8,9,10);
	
	printf("\r\r:hello, world:");
	printf("\r:%10s:", "hello, world");
	
	printf("\r\r(Strike a key for more)");
	
	pause(0);
	
	printf("\r\r:hello, world:");
	printf("\r:%-10s:", "hello, world");
	
	printf("\r\r:        hello, world:");
	printf("\r:%20s:", "hello, world");
	
	printf("\r\r:hello, world        :");
	printf("\r:%-20s:", "hello, world");
	 
	printf("\r\r:          hello, wor:");
	printf("\r:%20.10s:", "hello, world");
	
	printf("\r\r:hello, wor          :");
	printf("\r:%-20.10s:", "hello, world");
	
	printf("\r\r:hello, wor:");
	printf("\r:%.10s:", "hello, world");
	
	}
	
    printf("\r\r***End of Test***\r(Strike a key to stop)");
    pause(0);
    unlink("testLibFile");
    exit(0);
    }













