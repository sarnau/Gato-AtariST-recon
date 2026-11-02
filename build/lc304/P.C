short tab[10];
short g1, g2;
f()
{
	long i;
	for (i = 0; i < 10; )
		tab[i++] = 1;
	g1 = 2;
	g2 = g1;
}
