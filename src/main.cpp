#include <iostream>
#include "app.h"


using namespace std;

int main(int argc, char **argv) {
    auto *app = new App();
    int rc = app->create(argc,argv);
    if(rc!=0) {
        std::cerr<<"create app failed";
    }

    delete app;
}