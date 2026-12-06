#pragma once
#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include <deque>
#include <list>
#include <memory>
#include <string>
#include <functional>
#include "Template/Collection.h"

class Session;
class Ticket;

class Stl_Analyzer {
private:
    static std::list<std::string> action_history;
    // Используем std::less<> (прозрачный компаратор)
    static std::multimap<std::string, std::shared_ptr<Ticket>, std::less<>> ticket_catalog;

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

    // --- Дополнительные требования ---
    static void demo_add_remove(std::vector<std::shared_ptr<Ticket>>& tickets);
    static void demo_search_multiple_criteria(const std::vector<std::shared_ptr<Ticket>>& tickets);
    static void demo_sorting(const std::vector<std::shared_ptr<Ticket>>& tickets);
    static void demo_min_max(const std::vector<std::shared_ptr<Ticket>>& tickets);
    static void demo_count_if(const std::vector<std::shared_ptr<Ticket>>& tickets);
    static void demo_grouping(const std::vector<std::shared_ptr<Ticket>>& tickets);
    static void demo_statistics(const std::vector<std::shared_ptr<Ticket>>& tickets);
};