//  projet.cc Lars Clausen,Luca Gubelmann V2 50% / 50%
#include <iostream>
#include <string>
#include <gtkmm/application.h>
#include <gtkmm/window.h>
#include "gui.h"
#include "tools.h"
#include "jeu.h"

using namespace std;

int main(int argc, char* argv[]) {
    string filename="";
    if (argc > 1){
        filename =  argv[1];

    }
    
    auto app = Gtk::Application::create();
    return app->make_window_and_run<My_window>(1, argv, filename);
    
    return 0;
}


