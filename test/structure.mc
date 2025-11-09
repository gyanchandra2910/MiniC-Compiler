struct Point {
	int x;
	int y;
};

void main()
{
	struct Point p;
	struct Point *ptr;
	
	p.x = 10;
	p.y = 20;
	
	ptr = &p;
	
	write("Direct access: p.x = ");
	write(p.x);
	write(", p.y = ");
	write(p.y);
	write("\n");
	
	write("Pointer access: ptr->x = ");
	write(ptr->x);
	write(", ptr->y = ");
	write(ptr->y);
	write("\n");
	
	ptr->x = 100;
	ptr->y = 200;
	
	write("After ptr->x = 100, ptr->y = 200:\n");
	write("p.x = ");
	write(p.x);
	write(", p.y = ");
	write(p.y);
	write("\n");
}
