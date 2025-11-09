void main()
{
    int i;
    i = 0;
    
    while (1) {
        i = i + 1;
        
        if (i == 5) {
            continue;
        }
        
        if (i == 8) {
            break;  
        }
        
        write("i = ");
        write(i);
        write("\n");
    }
    write("After Loop ended\n");
    write("i = ");
    write(i);
    write("\n");
}
