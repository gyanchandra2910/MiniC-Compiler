void main()
{
	int x;
	int p;
	
	x = 42;
	p = &x;
	
	write("x = ");
	write(x);
	write("\n");
	
	write("*p = ");
	write(*p);
	write("\n");
	
	*p = 100;
	write("After *p = 100, x = ");
	write(x);
	write("\n");
}

