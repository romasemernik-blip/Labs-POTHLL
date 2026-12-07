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
    auto hall5 = make_shared<Hall>(5, 90, "Green");
    auto hall6 = make_shared<Hall>(6, 150, "Red");
    auto hall7 = make_shared<Hall>(7, 60, "Blue");
    auto hall8 = make_shared<Hall>(8, 300, "IMAX");
    auto hall9 = make_shared<Hall>(9, 25, "Small Premium");
    auto hall10 = make_shared<Hall>(10, 80, "Luxury");

    halls.add(hall1); halls.add(hall2); halls.add(hall3); halls.add(hall4); halls.add(hall5);
    halls.add(hall6); halls.add(hall7); halls.add(hall8); halls.add(hall9); halls.add(hall10);

    auto date1 = make_shared<Date>(2026, 2, 12);
    auto date2 = make_shared<Date>(2025, 12, 12);
    auto date3 = make_shared<Date>(2026, 5, 20);
    auto date4 = make_shared<Date>(2026, 7, 1);
    auto date5 = make_shared<Date>(2026, 8, 15);

    auto time1 = make_shared<Time>(10, 0);
    auto time2 = make_shared<Time>(13, 30);
    auto time3 = make_shared<Time>(18, 20);
    auto time4 = make_shared<Time>(21, 0);
    auto time5 = make_shared<Time>(23, 45);

    auto session1 = make_shared<Session>("Breaking Bad", time1, date1, hall5);
    auto session2 = make_shared<Session>("Stranger Things", time3, date2, hall2);
    auto session3 = make_shared<Session>("Dune: Part Two", time2, date3, hall4);
    auto session4 = make_shared<Session>("Kung Fu Panda 5", time1, date1, hall1);
    auto session5 = make_shared<Session>("Oppenheimer", time4, date2, hall6);
    auto session6 = make_shared<Session>("Interstellar", time5, date3, hall8);
    auto session7 = make_shared<Session>("Breaking Bad", time3, date4, hall7);
    auto session8 = make_shared<Session>("Dune: Part Two", time4, date5, hall9);
    auto session9 = make_shared<Session>("Stranger Things", time2, date4, hall10);
    auto session10 = make_shared<Session>("Kung Fu Panda 5", time1, date5, hall3);
    auto session11 = make_shared<Session>("Interstellar", time5, date1, hall8);
    auto session12 = make_shared<Session>("Oppenheimer", time4, date5, hall6);

    sessions.add(session1); sessions.add(session2); sessions.add(session3);
    sessions.add(session4); sessions.add(session5); sessions.add(session6);
    sessions.add(session7); sessions.add(session8); sessions.add(session9);
    sessions.add(session10); sessions.add(session11); sessions.add(session12);

    auto ticket1 = make_shared<Standard_ticket>(2, 7, 12.3f, session1, "Zone A");
    auto ticket2 = make_shared<Vip_ticket>(3, 4, 10.3f, session2, true, true);
    auto ticket3 = make_shared<Discount_ticket>(1, 5, 10.0f, session1, 30, "Ivanov");
    auto ticket4 = make_shared<Kids_ticket>(4, 10, 8.0f, session4, "Petya", 8);
    auto ticket5 = make_shared<Couple_ticket>(5, 1, 12.0f, session2, "Anna", "Oleg", 2);
    auto ticket6 = make_shared<Standard_ticket>(10, 50, 15.0f, session3, "VIP Zone");
    auto ticket7 = make_shared<Discount_ticket>(8, 20, 20.0f, session5, 50, "Petrov");
    auto ticket8 = make_shared<Vip_ticket>(6, 30, 25.0f, session6, true, false);
    auto ticket9 = make_shared<Kids_ticket>(7, 15, 9.5f, session10, "Masha", 6);
    auto ticket10 = make_shared<Standard_ticket>(11, 100, 18.0f, session6, "Center");
    auto ticket11 = make_shared<Couple_ticket>(12, 3, 22.0f, session9, "Ivan", "Maria", 4);
    auto ticket12 = make_shared<Discount_ticket>(9, 8, 11.0f, session7, 20, "Sidorov");
    auto ticket13 = make_shared<Vip_ticket>(2, 22, 30.0f, session8, false, true);
    auto ticket14 = make_shared<Standard_ticket>(3, 15, 14.5f, session11, "Balcony");
    auto ticket15 = make_shared<Kids_ticket>(5, 9, 7.0f, session12, "Vanya", 10);

    tickets.add(ticket1); tickets.add(ticket2); tickets.add(ticket3);
    tickets.add(ticket4); tickets.add(ticket5); tickets.add(ticket6);
    tickets.add(ticket7); tickets.add(ticket8); tickets.add(ticket9);
    tickets.add(ticket10); tickets.add(ticket11); tickets.add(ticket12);
    tickets.add(ticket13); tickets.add(ticket14); tickets.add(ticket15);

    system.in_shared_ticket(ticket1);
    system.in_shared_ticket(ticket2);
    system.in_shared_ticket(ticket3);
    system.in_shared_ticket(ticket4);
    system.in_shared_ticket(ticket5);
    system.in_shared_ticket(ticket6);
    system.in_shared_ticket(ticket7);
    system.in_shared_ticket(ticket8);
    system.in_shared_ticket(ticket9);
    system.in_shared_ticket(ticket10);
    system.in_shared_ticket(ticket11);
    system.in_shared_ticket(ticket12);
    system.in_shared_ticket(ticket13);
    system.in_shared_ticket(ticket14);
    system.in_shared_ticket(ticket15);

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