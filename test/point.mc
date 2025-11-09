struct Point {
    int x;
    int y;
};

void main()
{
    struct Point p1;
    struct Point p2;
    struct Point sum;
    
    p1.x = 10;
    p1.y = 20;
    
    p2.x = 3;
    p2.y = 7;
    
    write("Point1 = ");
    write(p1.x);
    write(", ");
    write(p1.y);
    write("\n");
    
    write("Point2 = ");
    write(p2.x);
    write(", ");
    write(p2.y);
    write("\n");
    
    sum.x = p1.x + p2.x;
    sum.y = p1.y + p2.y;
    
    write("Sum = ");
    write(sum.x);
    write(", ");
    write(sum.y);
    write("\n");
}
