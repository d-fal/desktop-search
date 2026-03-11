#ifndef __GUI__H__
#define __GUI__H__

#include <gdkmm/display.h>
#include <gdkmm/clipboard.h>
#include <gtkmm.h>
#include <thread>
#include <atomic>
#include "search_db.h"

class MainWindow : public Gtk::Window {
public:

    MainWindow(SearchDB *db);
    ~MainWindow();
private:
    void on_enter_pressed();
    void position_at_top();
    void copyToClipboard(const std::string& text);
    void update_suggestions();
    void execute_selected();

    SearchDB *db;
    Gtk::Box box;
    Gtk::Entry entry;
    Gtk::ScrolledWindow suggestions_scroll;
    Gtk::ListBox suggestions_list;
    std::vector<SearchResult> current_results;
    Gtk::ScrolledWindow scrolled;
    Gtk::TextView view;

    std::atomic<bool> search_in_progress{false};
};



#endif