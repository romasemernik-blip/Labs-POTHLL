#include "Function/Menu/Header/Eighth_lab_menu.h"
#include "Class/Header/Ticket_system.h"
#include "Class/Header/Stl_analyzer.h"
#include "Class/Header/Session.h"
#include "Function/Read/Header/Read.h"
#include <iostream>
#include <vector>

using namespace std;

void menu_eighth_lab(Ticket_system& system, const Collection<shared_ptr<Session>>& sessions) {
    while (true) {
        cout << "\n--- LAB 8: STL CONTAINERS & ALGORITHMS ---\n";
        cout << "1. Group sessions by film (std::map)\n";
        cout << "2. Show unique films (std::set)\n";
        cout << "3. Count ticket types (std::unordered_map)\n";
        cout << "4. Analyze ticket prices (sort, max_element, count_if)\n";
        cout << "5. Demo std::deque (Queue)\n";
        cout << "6. Add action to history (std::list)\n";
        cout << "7. Print action history (std::list)\n";
        cout << "8. Build and print catalog (std::multimap)\n";
        cout << "--- Additional STL features ---\n";
        cout << "9. Demo Add & Remove (vector)\n";
        cout << "10. Search by multiple criteria (find_if)\n";
        cout << "11. Advanced sorting (sort)\n";
        cout << "12. Min and Max elements\n";
        cout << "13. Counting with conditions (count_if)\n";
        cout << "14. Grouping (map)\n";
        cout << "15. Statistics (accumulate)\n";
        cout << "0. Back\n";

        int choice = read_int("Choice: ");
        if (choice == 0) return;

        vector<shared_ptr<Ticket>> all_tickets;
        for (size_t i = 0; i < system.get_reservation().size(); ++i) {
            all_tickets.push_back(system.get_reservation().at(i));
        }

        try {
            switch (choice) {
                case 1: Stl_Analyzer::group_sessions_by_film(sessions); break;
                case 2: Stl_Analyzer::print_unique_films(sessions); break;
                case 3: Stl_Analyzer::count_tickets_by_type(all_tickets); break;
                case 4: Stl_Analyzer::analyze_tickets(all_tickets); break;
                case 5: Stl_Analyzer::demo_deque(); break;
                case 6: {
                    string action = read_string("Enter action description: ");
                    Stl_Analyzer::add_action_to_history(action);
                    cout << "[OK] Action added.\n";
                    break;
                }
                case 7: Stl_Analyzer::print_history(); break;
                case 8: 
                    Stl_Analyzer::build_ticket_catalog(all_tickets); 
                    Stl_Analyzer::print_catalog();
                    break;
                case 9: Stl_Analyzer::demo_add_remove(all_tickets); break;
                case 10: Stl_Analyzer::demo_search_multiple_criteria(all_tickets); break;
                case 11: Stl_Analyzer::demo_sorting(all_tickets); break;
                case 12: Stl_Analyzer::demo_min_max(all_tickets); break;
                case 13: Stl_Analyzer::demo_count_if(all_tickets); break;
                case 14: Stl_Analyzer::demo_grouping(all_tickets); break;
                case 15: Stl_Analyzer::demo_statistics(all_tickets); break;
                default: cout << "Invalid choice.\n";
            }
        }
        catch (const std::exception& e) {
            cout << "[STL ERROR] " << e.what() << "\n";
        }
    }
}