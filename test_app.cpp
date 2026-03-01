
    #include "mylib/MyLibrary.h"
    #include <iostream>

   
    int main() {
        mylib::printGreeting();
        std::cout << "2 + 3 = " << mylib::add(2, 3) << std::endl;
        return 0;
    }