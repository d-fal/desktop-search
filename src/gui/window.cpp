#include <sstream>
#include <vector>
#include <iostream>
#include <thread>
#include <cstdio>
#include <sqlite3.h>
#include <filesystem>
#include <cstdlib>

#include "base_window.h"

MainWindow::MainWindow(SearchDB *sdb) : db(sdb)
{
        set_title("Search box ...");
        set_default_size(200, 200); // Increased height to accommodate taller scrolled area
        set_decorated(false);

        // Ensure window is destroyed (not just hidden) when closed
        // This makes the app quit properly
        set_hide_on_close(true);

        // Set rounded corners
        auto window_css = Gtk::CssProvider::create();
        window_css->load_from_data(
            "window {\n"
            "  border-radius: 15px; opacity: 0.85;padding: 20px; background-color: #2a2a2a;\n"
            "}");
        get_style_context()->add_provider(window_css, GTK_STYLE_PROVIDER_PRIORITY_USER);

        // Configure the box
        box.set_orientation(Gtk::Orientation::VERTICAL);
        box.set_halign(Gtk::Align::CENTER);
        box.set_valign(Gtk::Align::CENTER);

        // Configure the entry (text box)
        entry.set_placeholder_text("Search...");
        entry.set_size_request(400, -1);

        // Handle all key-presses on the window level
        auto key_controller = Gtk::EventControllerKey::create();
        key_controller->set_propagation_phase(Gtk::PropagationPhase::CAPTURE);
        key_controller->signal_key_pressed().connect(
            [&](guint keyval, guint, Gdk::ModifierType)
            {
                    if (keyval == GDK_KEY_Escape)
                    {
                            close();
                            return true;
                    }
                    else if (keyval == GDK_KEY_Return)
                    {
                            on_enter_pressed();
                            return true;
                    }
                    else if (keyval == GDK_KEY_Down)
                    {
                            auto *row = suggestions_list.get_selected_row();
                            int next = row ? row->get_index() + 1 : 0;
                            auto *next_row = suggestions_list.get_row_at_index(next);
                            if (next_row)
                                    suggestions_list.select_row(*next_row);
                            return true;
                    }
                    else if (keyval == GDK_KEY_Up)
                    {
                            auto *row = suggestions_list.get_selected_row();
                            if (row && row->get_index() > 0)
                            {
                                    auto *prev = suggestions_list.get_row_at_index(row->get_index() - 1);
                                    if (prev)
                                            suggestions_list.select_row(*prev);
                            }
                            return true;
                    }
                    return false;
            },
            false);
        add_controller(key_controller);

        // Populate suggestions as the user types
        entry.signal_changed().connect([this]()
                                       { update_suggestions(); });

        box.append(entry);

        // Suggestions dropdown
        auto list_css = Gtk::CssProvider::create();
        list_css->load_from_data(
            "listbox { background-color: #1e1e1e; border-radius: 8px; }"
            "row { padding: 6px 12px; color: #cccccc; }"
            "row:selected { background-color: #404040; color: #ffffff; }");
        suggestions_list.get_style_context()->add_provider(list_css, GTK_STYLE_PROVIDER_PRIORITY_USER);
        suggestions_list.set_selection_mode(Gtk::SelectionMode::SINGLE);

        suggestions_scroll.set_child(suggestions_list);
        suggestions_scroll.set_max_content_height(200);
        suggestions_scroll.set_propagate_natural_height(true);
        suggestions_scroll.set_visible(false);
        box.append(suggestions_scroll);

        // Make TextView background transparent
        auto css_provider = Gtk::CssProvider::create();
        css_provider->load_from_data("textview { background-color: transparent; margin: 10px; color: #67a866; font-weight: bolder;}");
        view.get_style_context()->add_provider(css_provider, GTK_STYLE_PROVIDER_PRIORITY_USER);

        scrolled.set_child(view);
        scrolled.set_vexpand(true);
        scrolled.set_size_request(-1, 200);
        box.append(scrolled);

        // Set box as window content
        set_child(box);
        // Ensure entry always has focus
        entry.grab_focus();
        // // Re-grab focus when window is shown or gains focus
        signal_show().connect([this]()
                              { entry.grab_focus(); });
}

MainWindow::~MainWindow()
{
        std::cout << "delete main window\n";
}

void MainWindow::position_at_top()
{
        // Position window at top of screen
        // This can be implemented later if needed
}

void MainWindow::copyToClipboard(const std::string &text)
{
        auto display = Gdk::Display::get_default();
        if (display)
        {
                auto clipboard = display->get_clipboard();
                if (clipboard)
                {
                        clipboard->set_text(text);
                }
        }
}

void MainWindow::update_suggestions()
{
        while (auto *row = suggestions_list.get_row_at_index(0))
                suggestions_list.remove(*row);

        std::string query = entry.get_text();
        if (query.empty())
        {
                suggestions_scroll.set_visible(false);
                current_results.clear();
                return;
        }

        current_results = db->search_all(query);
        for (const auto &r : current_results)
        {
                auto *label = Gtk::make_managed<Gtk::Label>(r.keyword + " => (" + r.details + ")");
                label->set_xalign(0.0f);
                suggestions_list.append(*label);
        }
        suggestions_scroll.set_visible(!current_results.empty());
}

void MainWindow::execute_selected()
{
        auto *row = suggestions_list.get_selected_row();
        if (!row || current_results.empty())
                return;

        int idx = row->get_index();
        if (idx < 0 || idx >= static_cast<int>(current_results.size()))
                return;

        const auto result = current_results[idx];
        entry.set_text("");
        suggestions_scroll.set_visible(false);

        std::string output;
        FILE *pipe = popen(result.command.c_str(), "r");
        if (pipe)
        {
                char buf[128];
                while (fgets(buf, sizeof(buf), pipe))
                        output += buf;
                pclose(pipe);
        }

        auto buffer = view.get_buffer();
        if (output.empty())
        {
                buffer->set_text(result.command + "\n\nDone (no output).");
        }
        else
        {
                while (!output.empty() && output.back() == '\n')
                        output.pop_back();
             
                if (result.kind == 1)
                {
                        copyToClipboard(output);
                        buffer->set_text("✓ Copied to clipboard!\n");
                }
                else if (result.kind == 2)
                {
                        buffer->set_text("✓ " + output + "\nAlso copied to clipboard!\n");
                        copyToClipboard(output);
                }
                else
                {
                        buffer->set_text(output);
                }
        }
}

void MainWindow::on_enter_pressed()
{
        execute_selected();
}
