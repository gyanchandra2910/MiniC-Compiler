void main()
{
    string s;
    int i;
    bool isPalindrome;
    int len;
    
    write("Enter a string: ");
    read(s);
    
    len = 0;
    while (s[len] != 0) {
        len = len + 1;
    }
    
    isPalindrome = true;
    
    for (i = 0; i < len / 2; i = i + 1) {
        if (s[i] != s[len - 1 - i]) {
            isPalindrome = false;
        }
    }
    
    if (isPalindrome) {
        write("Palindrome");
    } else {
        write("Not Palindrome");
    }
}