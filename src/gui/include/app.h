#ifndef __MAIN_APP__H__
#define __MAIN_APP__H__

#include <gtkmm.h>
#include "search_db.h"
#include "base_window.h"

class App : public Gtk::Application {

protected:
    SearchDB *db;
    MainWindow *window;
    void on_activate() override ;

public:
    App();
    ~App();
    int create(int argc, char* argv[]);
};

#endif