#pragma once
#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include <deque>
#include <list>
#include <memory>
#include <string>
#include "Template/Collection.h"

class Session;
class Ticket;

class Stl_Analyzer {
private:
    static std::list<std::string> action_history;
    static std::multimap<std::string, std::shared_ptr<Ticket>> ticket_catalog;

public:
    // --- Работа с std::list ---
    static void add_action_to_history(const std::string& action);
    static void print_history();
    static void clear_history();

    // --- Работа с std::multimap ---
    static void build_ticket_catalog(const std::vector<std::shared_ptr<Ticket>>& tickets);
    static void print_catalog();

    // --- Работа с map, set, unordered_map ---
    static void group_sessions_by_film(const Collection<std::shared_ptr<Session>>& sessions);
    static void print_unique_films(const Collection<std::shared_ptr<Session>>& sessions);
    static void count_tickets_by_type(const std::vector<std::shared_ptr<Ticket>>& tickets);

    // --- Алгоритмы STL ---
    static void analyze_tickets(const std::vector<std::shared_ptr<Ticket>>& tickets);
    static void demo_deque();

    // ==========================================
    // НОВЫЕ МЕТОДЫ ДЛЯ ВЫПОЛНЕНИЯ ВСЕХ ТРЕБОВАНИЙ ТЗ
    // ==========================================
    
    // 1. Добавление и удаление (vector)
    static void demo_add_remove(std::vector<std::shared_ptr<Ticket>>& tickets);

    // 2. Поиск по нескольким критериям (find_if)
    static void demo_search_multiple_criteria(const std::vector<std::shared_ptr<Ticket>>& tickets);

    // 3. Сортировка (sort) по разным критериям
    static void demo_sorting(const std::vector<std::shared_ptr<Ticket>>& tickets);

    // 4. Мин и Макс (min_element, max_element)
    static void demo_min_max(const std::vector<std::shared_ptr<Ticket>>& tickets);

    // 5. Подсчет по условию (count_if)
    static void demo_count_if(const std::vector<std::shared_ptr<Ticket>>& tickets);

    // 6. Группировка (map)
    static void demo_grouping(const std::vector<std::shared_ptr<Ticket>>& tickets);

    // 7. Статистика (accumulate)
    static void demo_statistics(const std::vector<std::shared_ptr<Ticket>>& tickets);
};