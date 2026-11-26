#include "complex.hpp"

int main(){
    Complex a(10, 5);
    Complex b(-2, -5);
    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;
    
    std::cout << "Enter complex: " << std::endl;
    Complex c(0, 0);
    std::cin >> c;
    std::cout << "c: " << c << std::endl;

    std::cout << "\nArithmetics: " << std::endl;
    std::cout << "a + b = " << a + b << std::endl;
    std::cout << "a - b = " << a - b << std::endl;
    std::cout << "a * b = " << a * b << std::endl;
    std::cout << "a / b = " << a / b << std::endl; 

    std::cout << "\nEquality:" << std::endl;
    Complex d;
    d = a;
    std::cout << "d = a: " << d << std::endl;
    
    std::cout << "\nIncrease/decrease:" << std::endl;
    d += b;
    std::cout << "d += b: " << d << std::endl;
    d -= b;
    std::cout << "d -= b: " << d << std::endl;
    
    std::cout << "\nIncrement (post/past):" << std::endl;
    std::cout << "d = " << d << std::endl;
    ++d;
    std::cout << "++d = " << d << std::endl;
    Complex old1 = d++;
    std::cout << "d++ = " << d << " returned: " << old1 << std::endl;

    std::cout << "\nDecrement (post/past):" << std::endl;
    --d;
    std::cout << "--d = " << d << std::endl;
    Complex old2 = d--;
    std::cout << "d-- = " << d << " returned: " << old2 << std::endl;

    std::cout << "\nCompare:" << std::endl;
    Complex e(3, 4);
    Complex f(1, 1);
    Complex g(3, 4);
    
    std::cout << "e = " << e << std::endl;
    std::cout << "f = " << f << std::endl;
    std::cout << "g = " << g << std::endl;
    
    std::cout << "\ne > f: " << (e > f ? "true" : "false") << std::endl;
    std::cout << "e < f: " << (e < f ? "true" : "false") << std::endl;
    std::cout << "e == g: " << (e == g ? "true" : "false") << std::endl;
    std::cout << "e != f: " << (e != f ? "true" : "false") << std::endl;

    std::cout << "\nMethod show: " << std::endl;
    std::cout << "e = ";
    e.show();
}