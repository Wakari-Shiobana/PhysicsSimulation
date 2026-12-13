#include "Collision/CollisionApplication.h"

#include <exception>
#include <iostream>

int main(){
    try{
        CollisionApplication app;
        app.Run();
    }
    catch(const std::exception& e){
        std::cerr << "Error: " << e.what() << '\n';
        return -1;
    }

    return 0;
}