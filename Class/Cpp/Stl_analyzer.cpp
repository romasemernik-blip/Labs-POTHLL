#include "Class/Header/Stl_analyzer.h"
#include "Class/Header/Session.h"
#include "Class/Header/Ticket.h"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <map>
#include <set>
#include <unordered_map>
#include <deque>
#include <list>
#include <vector>

using namespace std;

// Инициализация статических контейнеров
list<string> Stl_Analyzer::action_history;
multimap<string, shared_ptr<Ticket>, less<>> Stl_Analyzer::ticket_catalog;

// ==========================================
// РАБОТА С std::list (История действий)
// ==========================================
void Stl_Analyzer::add_action_to_history(const string& action) {
    action_history.emplace_back(action);
    if (action_history.size() > 10) action_history.pop_front();
}

void Stl_Analyzer::print_history() {
    cout << "\n--- Action History (std::list) ---\n";
    for (const auto& act : action_history) cout << "- " << act << "\n";
}

void Stl_Analyzer::clear_history() {
    action_history.clear();
    cout << "[OK] History cleared.\n";
}

// ==========================================
// РАБОТА С std::multimap (Каталог по фильмам)
// ==========================================
void Stl_Analyzer::build_ticket_catalog(const vector<shared_ptr<Ticket>>& tickets) {
    ticket_catalog.clear();
    for_each(tickets.begin(), tickets.end(), [](const shared_ptr<Ticket>& t) {
        ticket_catalog.emplace(t->get_session()->get_film(), t);
    });
    cout << "[OK] Catalog built. Total records: " << ticket_catalog.size() << "\n";
}

void Stl_Analyzer::print_catalog() {
    if (ticket_catalog.empty()) { cout << "Catalog is empty.\n"; return; }
    
    cout << "\n--- Ticket Catalog (std::multimap) ---\n";
    string current_film = "";
    
    // Структурное связывание (C++17)
    for (const auto& [film, ticket] : ticket_catalog) {
        if (film != current_film) {
            current_film = film;
            cout << "Film: " << current_film << "\n";
        }
        cout << "   -> [" << ticket->type_name() << "] Row " 
             << ticket->get_row() << ", Place " << ticket->get_place() << "\n";
    }
}

// ==========================================
// РАБОТА С std::map (Группировка)
// ==========================================
void Stl_Analyzer::group_sessions_by_film(const Collection<shared_ptr<Session>>& sessions) {
    map<string, int, less<>> film_counts;
    
    for_each(sessions.begin(), sessions.end(), [&film_counts](const shared_ptr<Session>& s) {
        film_counts[s->get_film()]++;
    });

    cout << "\n--- Sessions grouped by film (std::map) ---\n";
    for (const auto& [film, count] : film_counts) {
        cout << "Film: " << film << " | Sessions: " << count << "\n";
    }
}

// ==========================================
// РАБОТА С std::set (Уникальные элементы)
// ==========================================
void Stl_Analyzer::print_unique_films(const Collection<shared_ptr<Session>>& sessions) {
    set<string, less<>> unique_films;
    
    for_each(sessions.begin(), sessions.end(), [&unique_films](const shared_ptr<Session>& s) {
        unique_films.insert(s->get_film());
    });

    cout << "\n--- Unique films (std::set) ---\n";
    for (const auto& film : unique_films) cout << "- " << film << "\n";
}

// ==========================================
// РАБОТА С std::unordered_map (Статистика)
// ==========================================
void Stl_Analyzer::count_tickets_by_type(const vector<shared_ptr<Ticket>>& tickets) {
    unordered_map<string, int> type_counts;
    
    for_each(tickets.begin(), tickets.end(), [&type_counts](const shared_ptr<Ticket>& t) {
        type_counts[t->type_name()]++;
    });

    cout << "\n--- Ticket counts by type (std::unordered_map) ---\n";
    for (const auto& [type, count] : type_counts) {
        cout << "Type: " << type << " | Count: " << count << "\n";
    }
}

// ==========================================
// 6. АЛГОРИТМЫ STL (sort, max_element, count_if)
// ==========================================
void Stl_Analyzer::analyze_tickets(const vector<shared_ptr<Ticket>>& tickets) {
    if (tickets.empty()) return;

    vector<shared_ptr<Ticket>> sorted_tickets = tickets;
    sort(sorted_tickets.begin(), sorted_tickets.end(), 
        [](const shared_ptr<Ticket>& a, const shared_ptr<Ticket>& b) {
            return a->get_price() < b->get_price();
        });

    cout << "\n--- Sorted tickets by price ---\n";
    for (const auto& t : sorted_tickets) cout << "Price: " << t->get_price() << " | Type: " << t->type_name() << "\n";

    auto max_it = max_element(tickets.begin(), tickets.end(),
        [](const shared_ptr<Ticket>& a, const shared_ptr<Ticket>& b) {
            return a->get_price() < b->get_price();
        });
    cout << "Max price: " << (*max_it)->get_price() << "\n";

    int expensive_count = count_if(tickets.begin(), tickets.end(),
        [](const shared_ptr<Ticket>& t) { return t->get_price() > 20.0f; });
    cout << "Tickets with price > 20: " << expensive_count << "\n";
}

// ==========================================
// РАБОТА С std::deque (Двусторонняя очередь)
// ==========================================
void Stl_Analyzer::demo_deque() {
    deque<string> history;
    history.emplace_back("Action 1: Created Hall");
    history.emplace_back("Action 2: Sold Ticket");
    history.emplace_front("System Started");

    cout << "\n--- System Queue (std::deque) ---\n";
    for (const auto& action : history) cout << action << "\n";
}

// ==========================================
// 1. ДОБАВЛЕНИЕ И УДАЛЕНИЕ
// ==========================================
void Stl_Analyzer::demo_add_remove(vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Add & Remove (std::vector) ---\n";
    if (tickets.empty()) return;

    cout << "Original size: " << tickets.size() << "\n";
    tickets.emplace_back(tickets.front());
    cout << "After emplace_back: " << tickets.size() << "\n";

    auto it = remove_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) { return t->get_price() < 10.0f; });
    int removed_count = distance(it, tickets.end());
    tickets.erase(it, tickets.end());
    cout << "Removed " << removed_count << " cheap tickets. New size: " << tickets.size() << "\n";
}

// ==========================================
// 2. ПОИСК ПО КРИТЕРИЯМ
// ==========================================
void Stl_Analyzer::demo_search_multiple_criteria(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Search multiple criteria (std::find_if) ---\n";
    auto it = find_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) {
            return t->type_name() == "VIP" && t->get_price() > 20.0f;
        });

    if (it != tickets.end()) {
        cout << "Found VIP ticket > $20!\n";
        (*it)->print_ticket(cout);
    } else cout << "Not found.\n";
}

// ==========================================
// 3. СОРТИРОВКА
// ==========================================
void Stl_Analyzer::demo_sorting(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Sorting (std::sort) ---\n";
    if (tickets.empty()) return;

    vector<shared_ptr<Ticket>> sorted = tickets;
    sort(sorted.begin(), sorted.end(), 
        [](const shared_ptr<Ticket>& a, const shared_ptr<Ticket>& b) {
            if (a->type_name() != b->type_name()) return a->type_name() < b->type_name();
            return a->get_price() > b->get_price();
        });

    for (const auto& t : sorted) cout << "[" << t->type_name() << "] $" << t->get_price() << "\n";
}

// ==========================================
// 4. МИНИМУМ И МАКСИМУМ
// ==========================================
void Stl_Analyzer::demo_min_max(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Min & Max (min_element, max_element) ---\n";
    if (tickets.empty()) return;

    auto min_it = min_element(tickets.begin(), tickets.end(), 
        [](const auto& a, const auto& b) { return a->get_price() < b->get_price(); });
    auto max_it = max_element(tickets.begin(), tickets.end(), 
        [](const auto& a, const auto& b) { return a->get_price() < b->get_price(); });

    cout << "Cheapest ticket: " << (*min_it)->get_price() << "$\n";
    cout << "Most expensive: " << (*max_it)->get_price() << "$\n";
}

// ==========================================
// 5. ПОДСЧЕТ ПО УСЛОВИЮ
// ==========================================
void Stl_Analyzer::demo_count_if(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Count If (std::count_if) ---\n";
    int even_places = count_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) { return t->get_place() % 2 == 0; });
    int cheap = count_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) { return t->get_price() < 15.0f; });

    cout << "Tickets on even places: " << even_places << "\n";
    cout << "Cheap tickets (< $15): " << cheap << "\n";
}

// ==========================================
// 6. ГРУППИРОВКА
// ==========================================
void Stl_Analyzer::demo_grouping(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Grouping by film (std::map) ---\n";
    map<string, int, less<>> groups;
    
    for_each(tickets.begin(), tickets.end(), [&groups](const shared_ptr<Ticket>& t) {
        groups[t->get_session()->get_film()]++;
    });

    for (const auto& [film, count] : groups) {
        cout << "Film '" << film << "': " << count << " tickets\n";
    }
}

// ==========================================
// 7. СТАТИСТИКА
// ==========================================
void Stl_Analyzer::demo_statistics(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Statistics (std::accumulate) ---\n";
    if (tickets.empty()) return;

    float total_sum = accumulate(tickets.begin(), tickets.end(), 0.0f,
        [](float sum, const shared_ptr<Ticket>& t) { return sum + t->get_price(); });

    cout << "Total tickets: " << tickets.size() << "\n";
    cout << "Total revenue: $" << total_sum << "\n";
    cout << "Average price: $" << (total_sum / tickets.size()) << "\n";
}