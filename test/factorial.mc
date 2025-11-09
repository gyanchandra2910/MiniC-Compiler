void main()
{
    int n, f;
    write("Enter number:");
    read(n);
    f = factorial(n);
    write("The factorial of ");
    write(n);
    write("is:");
    write(f);
}

int factorial(int n)
{
    if (n == 1 || n==0) return 1;
    else return n * factorial(n-1);
}
