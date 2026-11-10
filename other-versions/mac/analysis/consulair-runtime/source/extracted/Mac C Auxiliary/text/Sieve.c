#include "stdio.h"

#define SIZE 8190
#define FALSE 0
#define TRUE 1
#define NTIMES 10
#define tickCount *((long *)0x16A)

char flags[SIZE+1];

#Options -I

main() /* compute primes using sieve of Eratosthenes */
  {
    register int  j, k, count, prime;
    register int i;
    register char *flag;
    long ticks;
    printf("10 iterations: ");
    
    ticks = -tickCount;
    flag = flags;
    
    for(i=1; i<=NTIMES; i++) {
        count = 0;
	for(j=0; j<=SIZE; j++)
	    flag[j]=TRUE;
	for(j=0; j<=SIZE; j++) {
	    if(flag[j]==TRUE) {
	        prime=j+j+3;
		for(k=j+prime; k<=SIZE; k+=prime)
		    flag[k]=FALSE; /* discard multiples */
		count++;
	    }
	}
    }

  ticks += tickCount;
  printf("\n%d primes in %0.2f seconds.\n", count, ticks/60.0);
  getchar();
  exit(0);
  }
 