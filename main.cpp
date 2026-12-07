#include <iostream>
#include <memory>
#include <vector>

#include "Class/Header/Hall.h"
#include "Class/Header/Session.h"
#include "Class/Header/Ticket.h"
#include "Class/Header/Standard_ticket.h"
#include "Class/Header/Vip_ticket.h"
#include "Class/Header/Discount_ticket.h"
#include "Class/Header/Kids_ticket.h"
#include "Class/Header/Couple_ticket.h"
#include "Class/Header/Ticket_system.h"
#include "Structure/Header/Date.h"
#include "Structure/Header/Time.h"
#include "Function/Read/Header/Read.h"

#include "Function/Menu/Header/Hall_menu.h"
#include "Function/Menu/Header/Session_menu.h"
#include "Function/Menu/Header/Ticket_menu.h"
#include "Function/Menu/Header/Ticket_system_menu.h"
#include "Function/Menu/Header/Second_lab_menu.h"
#include "Function/Menu/Header/Third_lab_menu.h"
#include "Function/Menu/Header/Fifth_lab_menu.h"
#include "Function/Menu/Header/Sixth_lab_menu.h"
#include "Function/Menu/Header/Seventh_lab_menu.h"
#include "Function/Menu/Header/Eighth_lab_menu.h"

#include "Template/Collection.h"
#include <Define_const.h>
#include "Exception/Header/All_exceptions.h"
#include "Class/File/Header/File_manager.h" 

using namespace std;

int main() {
  Collection<shared_ptr<Hall>> halls;
  Collection<shared_ptr<Session>> sessions;
  Collection<shared_ptr<Ticket>> tickets;
  Ticket_system system;

  File_Manager::log_action("PROGRAM STARTED");

  try {
    auto hall1 = make_shared<Hall>(1, 10, "Moon");
    auto hall2 = make_shared<Hall>(2, 5, "Spartac");
    auto hall3 = make_shared<Hall>(3, 200, "October");
    auto hall4 = make_shared<Hall>(4, 420, "Queen");
    auto hall5 = make_shared<Hall>(5, 90, "Moon");
    
    halls.add(hall1); halls.add(hall2); halls.add(hall3); halls.add(hall4); halls.add(hall5);

    auto date1 = make_shared<Date>(2026, 2, 12);
    auto date2 = make_shared<Date>(2025, 12, 12);
    auto time1 = make_shared<Time>(13, 30);
    auto time2 = make_shared<Time>(18, 20);

    auto session1 = make_shared<Session>("Breaking Bad", time1, date1, hall5);
    auto session2 = make_shared<Session>("Stranger Things", time2, date2, hall2);
    auto session3 = make_shared<Session>("Stranger Things", time2, date2, hall2);
    
    sessions.add(session1); sessions.add(session2); sessions.add(session3);

    hall5->add_session_to_schedule("13:30", session1);
    hall2->add_session_to_schedule("18:20", session2);
    hall2->add_session_to_schedule("18:20", session3);

    auto ticket1 = make_shared<Standard_ticket>(2, 7, 12.3f, session1);
    auto ticket2 = make_shared<Vip_ticket>(3, 4, 10.3f, session2, true, true);
    auto ticket3 = make_shared<Discount_ticket>(1, 5, 10.0f, session1, 30, "Ivanov");
    auto ticket4 = make_shared<Kids_ticket>(4, 10, 8.0f, session1, "Petya", 8);
    auto ticket5 = make_shared<Couple_ticket>(5, 1, 12.0f, session2, "Anna", "Oleg", 2);

    tickets.add(ticket1); tickets.add(ticket2); tickets.add(ticket3); tickets.add(ticket4); tickets.add(ticket5);

    system.in_shared_ticket(ticket1);
    system.in_shared_ticket(ticket2);
    system.in_shared_ticket(ticket3);
    system.in_shared_ticket(ticket4);
    system.in_shared_ticket(ticket5);
  } 
  catch (const Cinema_Exception& e) {
    cout << "Initialization failed: " << e.what() << "\n";
    File_Manager::log_action(string("INIT ERROR: ") + e.what());
    return 1;
  }

  while (true) {
    try {
      cout << "\nMAIN MENU\n";
      cout << "1. Hall\n";
      cout << "2. Session\n";
      cout << "3. Ticket\n";
      cout << "4. Ticket_system\n";
      cout << "5. For second lab\n";
      cout << "6. For third/fourth lab\n"; 
      cout << "7. For fifth lab (Templates)\n";
      cout << "8. For sixth lab (Exceptions)\n";
      cout << "9. For seventh lab (File I/O)\n";
      cout << "10. For eighth lab (STL)\n";
      cout << "67. Exit\n";

      int choice = read_int("Choice: ");

      switch (choice) {
          case 1: menu_hall(halls); break;
          case 2: menu_session(sessions, halls); break;
          case 3: menu_ticket(tickets, sessions); break;
          case 4: menu_ticket_system(system, tickets, sessions); break;
          case 5: menu_second_lab(halls, sessions, tickets, system); break;
          case 6: menu_third_lab(sessions, tickets, system); break;
          case 7: menu_fifth_lab(tickets, sessions); break;
          case 8: menu_sixth_lab(system, sessions, tickets, halls); break;
          case 9: menu_seventh_lab(system, halls, sessions); break;
          case 10: menu_eighth_lab(system, sessions); break;
          case EXIT_NUMBER: 
              File_Manager::log_action("PROGRAM EXITED NORMALLY");
              return 0;
          default: cout << "Invalid choice.\n"; break;
      }
    }
    catch (const Duplicate_Id_Exception& e)      { 
        cout << "[SEAT BUSY] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const Object_Not_Found_Exception& e)  { 
        cout << "[NOT FOUND] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const Limit_Exceeded_Exception& e)    { 
        cout << "[LIMIT] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const Out_Of_Range_Exception& e)      { 
        cout << "[RANGE] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const Invalid_Operation_Exception& e) { 
        cout << "[BAD OP] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const Relation_Exception& e)          { 
        cout << "[RELATION] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const Invalid_Data_Exception& e)      { 
        cout << "[DATA] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const Cinema_Exception& e)            { 
        cout << "[ERROR] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (const std::exception& e)              { 
        cout << "[STD] " << e.what() << "\n"; 
        File_Manager::log_action(string("ERROR: ") + e.what());
    }
    catch (...)                                  { 
        cout << "[UNKNOWN ERROR]\n"; 
        File_Manager::log_action("ERROR: Unknown exception");
    }
  }
}