#include <iostream>
#include "app.h"

App::App()
    : Gtk::Application("com.example.gtkmm4.desktop-searchs") {
            // Get database path from home directory
        const char *home = std::getenv("HOME");
        auto db_path = std::filesystem::path(home) / ".local" / "share" / "desktop-search" / "search.db";
        // Open SQLite database
        db = new SearchDB(db_path);
        db->createDB();
        window = new MainWindow(db);
}

App::~App() {
    std::cout<<"delete app\n";
    delete db;
    delete window;
}

void App::on_activate() {
    add_window(*window);
    window->present();
}

int App::create(int argc, char* argv[]) {
    auto app = Glib::RefPtr<App>(new App());
    return app->run(argc, argv);
}