#include "Class/Header/Stl_analyzer.h"
#include "Class/Header/Session.h"
#include "Class/Header/Ticket.h"
#include <iostream>
#include <algorithm>
#include <numeric> // Для std::accumulate
#include <map>
#include <set>
#include <unordered_map>
#include <deque>
#include <list>
#include <vector>

using namespace std;

// ... (Предыдущие методы остаются без изменений) ...

// ==========================================
// 1. ДОБАВЛЕНИЕ И УДАЛЕНИЕ (std::vector)
// ==========================================
void Stl_Analyzer::demo_add_remove(vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Add & Remove objects (std::vector) ---\n";
    if (tickets.empty()) {
        cout << "No tickets to remove.\n";
        return;
    }

    // Добавление (push_back)
    cout << "Original size: " << tickets.size() << "\n";
    // Имитируем добавление (для демо, создаем копию первого билета)
    auto new_ticket = tickets.front(); 
    tickets.push_back(new_ticket);
    cout << "After push_back (added a copy): " << tickets.size() << "\n";

    // Удаление (erase-remove idiom)
    // Удаляем все билеты с ценой меньше 10
    auto it = remove_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) { return t->get_price() < 10.0f; });
    
    int removed_count = distance(it, tickets.end());
    tickets.erase(it, tickets.end());
    
    cout << "Removed " << removed_count << " cheap tickets. New size: " << tickets.size() << "\n";
}

// ==========================================
// 2. ПОИСК ПО НЕСКОЛЬКИМ КРИТЕРИЯМ (std::find_if)
// ==========================================
void Stl_Analyzer::demo_search_multiple_criteria(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Search with multiple criteria (std::find_if) ---\n";
    // Ищем билет: VIP и цена > 20
    auto it = find_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) {
            return t->type_name() == "VIP" && t->get_price() > 20.0f;
        });

    if (it != tickets.end()) {
        cout << "Found matching ticket!\n";
        (*it)->print_ticket(cout);
    } else {
        cout << "No VIP ticket with price > 20 found.\n";
    }
}

// ==========================================
// 3. СОРТИРОВКА (std::sort)
// ==========================================
void Stl_Analyzer::demo_sorting(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Sorting (std::sort) ---\n";
    if (tickets.empty()) return;

    vector<shared_ptr<Ticket>> sorted = tickets;

    // Сортируем по типу билета (по алфавиту), затем по цене (по убыванию)
    sort(sorted.begin(), sorted.end(), 
        [](const shared_ptr<Ticket>& a, const shared_ptr<Ticket>& b) {
            if (a->type_name() != b->type_name()) {
                return a->type_name() < b->type_name();
            }
            return a->get_price() > b->get_price(); // Если типы равны, дороже - выше
        });

    cout << "Sorted by Type (A-Z), then Price (Desc):\n";
    for (const auto& t : sorted) {
        cout << "[" << t->type_name() << "] $" << t->get_price() << "\n";
    }
}

// ==========================================
// 4. МИНИМУМ И МАКСИМУМ (std::min_element, max_element)
// ==========================================
void Stl_Analyzer::demo_min_max(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Min & Max (std::min_element, max_element) ---\n";
    if (tickets.empty()) return;

    auto min_it = min_element(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& a, const shared_ptr<Ticket>& b) {
            return a->get_price() < b->get_price();
        });
    
    auto max_it = max_element(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& a, const shared_ptr<Ticket>& b) {
            return a->get_price() < b->get_price();
        });

    cout << "Cheapest ticket: " << (*min_it)->get_price() << "$\n";
    cout << "Most expensive ticket: " << (*max_it)->get_price() << "$\n";
}

// ==========================================
// 5. ПОДСЧЕТ ПО УСЛОВИЮ (std::count_if)
// ==========================================
void Stl_Analyzer::demo_count_if(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Count If (std::count_if) ---\n";
    // Считаем количество билетов, у которых номер места четный
    int even_places = count_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) { return t->get_place() % 2 == 0; });
    
    // Считаем количество билетов дешевле 15
    int cheap = count_if(tickets.begin(), tickets.end(), 
        [](const shared_ptr<Ticket>& t) { return t->get_price() < 15.0f; });

    cout << "Tickets on even places: " << even_places << "\n";
    cout << "Cheap tickets (< $15): " << cheap << "\n";
}

// ==========================================
// 6. ГРУППИРОВКА (std::map)
// ==========================================
void Stl_Analyzer::demo_grouping(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Grouping by session film (std::map) ---\n";
    map<string, int> groups;
    
    for_each(tickets.begin(), tickets.end(), [&groups](const shared_ptr<Ticket>& t) {
        groups[t->get_session()->get_film()]++;
    });

    for (const auto& pair : groups) {
        cout << "Film '" << pair.first << "': " << pair.second << " tickets\n";
    }
}

// ==========================================
// 7. СТАТИСТИКА (std::accumulate)
// ==========================================
void Stl_Analyzer::demo_statistics(const vector<shared_ptr<Ticket>>& tickets) {
    cout << "\n--- Statistics (std::accumulate) ---\n";
    if (tickets.empty()) return;

    // Сумма всех цен
    float total_sum = accumulate(tickets.begin(), tickets.end(), 0.0f,
        [](float sum, const shared_ptr<Ticket>& t) {
            return sum + t->get_price();
        });

    // Средняя цена
    float average = total_sum / tickets.size();

    cout << "Total tickets: " << tickets.size() << "\n";
    cout << "Total revenue: $" << total_sum << "\n";
    cout << "Average price: $" << average << "\n";
}